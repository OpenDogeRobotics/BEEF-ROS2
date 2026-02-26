// Copyright 2021 Open Source Robotics Foundation, Inc.
//
// Licensed under the Apache License, Version 2.0 (the "License");
// you may not use this file except in compliance with the License.
// You may obtain a copy of the License at
//
//     http://www.apache.org/licenses/LICENSE-2.0
//
// Unless required by applicable law or agreed to in writing, software
// distributed under the License is distributed on an "AS IS" BASIS,
// WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
// See the License for the specific language governing permissions and
// limitations under the License.

#include <unistd.h>

#include <chrono>
#include <map>
#include <memory>
#include <mutex>
#include <string>
#include <thread>
#include <utility>
#include <vector>

#include <gz/sim/components/Joint.hh>
#include <gz/sim/components/JointType.hh>
#include <gz/sim/components/Name.hh>
#include <gz/sim/components/ParentEntity.hh>
#include <gz/sim/components/World.hh>
#include <gz/sim/Model.hh>
#include <gz/plugin/Register.hh>


#include <controller_manager/controller_manager.hpp>

#include <hardware_interface/resource_manager.hpp>
#include <hardware_interface/component_parser.hpp>
#include <hardware_interface/types/hardware_interface_type_values.hpp>

#include <pluginlib/class_loader.hpp>

#include <rclcpp/rclcpp.hpp>

#include "gz_ros2_control/gz_ros2_control_plugin.hpp"
#include "gz_ros2_control/gz_system.hpp"

namespace gz_ros2_control
{
/// \brief Gazebo 资源管理器类，继承自硬件接口资源管理器
/// 负责管理 Gazebo 仿真中的硬件资源，包括关节、传感器等
class GZResourceManager : public hardware_interface::ResourceManager
{
public:
  /// \brief 构造函数
  /// \param[in] node ROS2 节点共享指针
  /// \param[in] ecm Gazebo 实体组件管理器
  /// \param[in] enabledJoints 启用的关节映射表
  GZResourceManager(
    rclcpp::Node::SharedPtr & node,
    sim::EntityComponentManager & ecm,
    std::map<std::string, sim::Entity> enabledJoints)
  : hardware_interface::ResourceManager(
      node->get_node_clock_interface(), node->get_node_logging_interface()),
    gz_system_loader_("gz_ros2_control", "gz_ros2_control::GazeboSimSystemInterface"),  // 初始化 Gazebo 系统加载器
    logger_(node->get_logger().get_child("GZResourceManager"))  // 初始化日志记录器
  {
    node_ = node;  // 保存节点指针
    ecm_ = &ecm;   // 保存实体组件管理器指针
    enabledJoints_ = enabledJoints;  // 保存启用的关节映射
  }

  GZResourceManager(const GZResourceManager &) = delete;

  /// \brief 当机器人描述从回调中初始化时由控制器管理器调用
  /// 负责加载和初始化硬件组件
  /// \param[in] params 资源管理器参数，包含机器人描述等信息
  /// \return 如果所有组件成功加载和初始化则返回 true
  bool load_and_initialize_components(
    const hardware_interface::ResourceManagerParams & params) override
  {
    components_are_loaded_and_initialized_ = true;  // 设置组件加载标志

    // 从 URDF 解析控制资源信息
    const auto hardware_info =
      hardware_interface::parse_control_resources_from_urdf(params.robot_description);

    // 遍历每个硬件信息
    for (const auto & individual_hardware_info : hardware_info) {
      std::string robot_hw_sim_type_str_ = individual_hardware_info.hardware_plugin_name;  // 获取硬件插件名称
      RCLCPP_DEBUG(
        logger_, "Load hardware interface %s ...",
        robot_hw_sim_type_str_.c_str());

      // 加载硬件接口插件
      std::unique_ptr<gz_ros2_control::GazeboSimSystemInterface> gzSimSystem;
      std::scoped_lock guard(resource_interfaces_lock_, claimed_command_interfaces_lock_);  // 加锁保护资源
      try {
        // 创建 Gazebo 仿真系统实例
        gzSimSystem = std::unique_ptr<gz_ros2_control::GazeboSimSystemInterface>(
          gz_system_loader_.createUnmanagedInstance(robot_hw_sim_type_str_));
      } catch (pluginlib::PluginlibException & ex) {
        RCLCPP_ERROR(
          logger_,
          "The plugin failed to load for some reason. Error: %s\n",
          ex.what());
        continue;  // 插件加载失败，继续下一个
      }

      // 初始化仿真系统
      if (!gzSimSystem->initSim(
          node_,
          enabledJoints_,
          individual_hardware_info,
          *ecm_,
          params.update_rate))
      {
        RCLCPP_FATAL(
          logger_, "Could not initialize robot simulation interface");
        components_are_loaded_and_initialized_ = false;
        break;
      }
      RCLCPP_DEBUG(
        logger_, "Initialized robot simulation interface %s!",
        robot_hw_sim_type_str_.c_str());

      hardware_interface::HardwareComponentParams component_params;
      component_params.hardware_info = individual_hardware_info;
      component_params.executor = params.executor;
      component_params.clock = params.clock;
      component_params.logger = params.logger;
      // 初始化硬件
      import_component(std::move(gzSimSystem), component_params);
    }

    return components_are_loaded_and_initialized_;
  }

private:
  std::shared_ptr<rclcpp::Node> node_;
  sim::EntityComponentManager * ecm_;
  std::map<std::string, sim::Entity> enabledJoints_;

  /// \brief 接口加载器
  pluginlib::ClassLoader<gz_ros2_control::GazeboSimSystemInterface> gz_system_loader_;

  rclcpp::Logger logger_;
};

//////////////////////////////////////////////////
class GazeboSimROS2ControlPluginPrivate
{
public:
  /// \brief 获取模型中启用的、唯一的、单轴关节列表。如果在插件配置中
  /// 未指定关节名称，则返回所有有效的单轴关节
  /// \param[in] _entity 正在为其配置插件的模型实体
  /// \param[in] _ecm Gazebo 实体组件管理器
  /// \return 包含所有启用关节的实体列表
  std::map<std::string, sim::Entity> GetEnabledJoints(
    const sim::Entity & _entity,
    sim::EntityComponentManager & _ecm) const;

  /// \brief Gazebo 中传感器的实体 ID。
  sim::Entity entity_;

  /// \brief 节点句柄
  std::shared_ptr<rclcpp::Node> node_{nullptr};

  /// \brief 执行器运行的线程
  std::thread thread_executor_spin_;

  /// \brief 用于运行控制器的执行器
  rclcpp::executors::MultiThreadedExecutor::SharedPtr executor_;

  /// \brief 时序
  rclcpp::Duration control_period_ = rclcpp::Duration(1, 0);

  /// \brief 控制器管理器
  std::shared_ptr<controller_manager::ControllerManager>
  controller_manager_{nullptr};

  /// \brief 上次调用更新方法的时间
  rclcpp::Time last_update_sim_time_ros_ =
    rclcpp::Time((int64_t)0, RCL_ROS_TIME);

  /// \brief ECM 指针
  sim::EntityComponentManager * ecm{nullptr};

  /// \brief 控制器更新频率
  int update_rate;
};

//////////////////////////////////////////////////
/// \brief 获取模型中启用的关节列表
/// 遍历模型中的所有关节，筛选出支持的单轴关节类型
/// \param[in] _entity 模型实体
/// \param[in] _ecm 实体组件管理器
/// \return 关节名称到实体的映射表
std::map<std::string, sim::Entity>
GazeboSimROS2ControlPluginPrivate::GetEnabledJoints(
  const sim::Entity & _entity,
  sim::EntityComponentManager & _ecm) const
{
  std::map<std::string, sim::Entity> output;  // 输出的关节映射表

  std::vector<std::string> enabledJoints;

  // 获取模型下所有关节实体
  auto jointEntities = _ecm.ChildrenByComponents(_entity, sim::components::Joint());

  // 遍历所有关节并验证它们是否可以启用
  for (const auto & jointEntity : jointEntities) {
    // 获取关节名称
    const auto jointName = _ecm.Component<sim::components::Name>(
      jointEntity)->Data();

    // 检查关节类型是否受支持（仅支持单轴关节）
    const auto * jointType = _ecm.Component<sim::components::JointType>(jointEntity);
    switch (jointType->Data()) {
      case sdf::JointType::PRISMATIC:   // 移动关节
      case sdf::JointType::REVOLUTE:    // 旋转关节
      case sdf::JointType::CONTINUOUS:  // 连续旋转关节
      case sdf::JointType::GEARBOX:     // 齿轮箱关节
        {
          // 支持的关节类型，继续处理
          break;
        }
      case sdf::JointType::FIXED:       // 固定关节
        {
          RCLCPP_INFO(
            node_->get_logger(),
            "[gz_ros2_control] Fixed joint [%s] (Entity=%lu)] is skipped",
            jointName.c_str(), jointEntity);
          continue;  // 跳过固定关节
        }
      case sdf::JointType::REVOLUTE2:   // 双轴旋转关节
      case sdf::JointType::SCREW:       // 螺旋关节
      case sdf::JointType::BALL:        // 球关节
      case sdf::JointType::UNIVERSAL:   // 万向关节
        {
          RCLCPP_WARN(
            node_->get_logger(),
            "[gz_ros2_control] Joint [%s] (Entity=%lu)] is of unsupported type."
            " Only joints with a single axis are supported.",
            jointName.c_str(), jointEntity);
          continue;  // 跳过不支持的多轴关节
        }
      default:
        {
          RCLCPP_WARN(
            node_->get_logger(),
            "[gz_ros2_control] Joint [%s] (Entity=%lu)] is of unknown type",
            jointName.c_str(), jointEntity);
          continue;  // 跳过未知类型关节
        }
    }
    output[jointName] = jointEntity;  // 添加有效关节到输出映射
  }

  return output;
}

//////////////////////////////////////////////////
/// \brief 构造函数
/// 初始化私有数据指针
GazeboSimROS2ControlPlugin::GazeboSimROS2ControlPlugin()
: dataPtr(std::make_unique<GazeboSimROS2ControlPluginPrivate>())
{
}

//////////////////////////////////////////////////
/// \brief 析构函数
/// 清理资源，停止控制器管理器线程
GazeboSimROS2ControlPlugin::~GazeboSimROS2ControlPlugin()
{
  // 停止控制器管理器线程
  if (!this->dataPtr->controller_manager_) {
    return;  // 如果控制器管理器不存在，直接返回
  }
  this->dataPtr->executor_->remove_node(this->dataPtr->controller_manager_);  // 从执行器中移除控制器管理器节点
  this->dataPtr->executor_->cancel();  // 取消执行器
  this->dataPtr->thread_executor_spin_.join();  // 等待执行器线程结束
}

//////////////////////////////////////////////////
/// \brief 配置插件
/// 在 Gazebo 仿真开始前配置 ROS2 控制插件
/// \param[in] _entity 插件附加的实体（应为模型）
/// \param[in] _sdf SDF 元素，包含插件配置参数
/// \param[in] _ecm 实体组件管理器
/// \param[in] 事件管理器（未使用）
void GazeboSimROS2ControlPlugin::Configure(
  const sim::Entity & _entity,
  const std::shared_ptr<const sdf::Element> & _sdf,
  sim::EntityComponentManager & _ecm,
  sim::EventManager &)
{
  rclcpp::Logger logger = rclcpp::get_logger("GazeboSimROS2ControlPlugin");  // 创建日志记录器
  
  // 验证插件是否附加到有效的模型
  const auto model = sim::Model(_entity);
  if (!model.Valid(_ecm)) {
    RCLCPP_ERROR(
      logger,
      "[Gazebo ROS 2 Control] Failed to initialize because [%s] (Entity=%lu)] is not a model."
      "Please make sure that Gazebo ROS 2 Control is attached to a valid model.",
      model.Name(_ecm).c_str(), _entity);
    return;  // 如果不是有效模型，退出配置
  }

  // 从 SDF 配置中获取参数文件名
  std::string paramFileName = _sdf->Get<std::string>("parameters");

  // 检查参数文件名是否为空
  if (paramFileName.empty()) {
    RCLCPP_ERROR(
      logger,
      "Gazebo ros2 control found an empty parameters file. Failed to initialize.");
    return;  // 参数文件名为空，退出配置
  }

  // 从 SDF 获取 ROS 参数
  std::vector<std::string> arguments = {"--ros-args"};  // 初始化 ROS 参数列表

  auto sdfPtr = const_cast<sdf::Element *>(_sdf.get());  // 获取可修改的 SDF 元素指针

  // 遍历所有参数文件配置
  sdf::ElementPtr argument_sdf_param = sdfPtr->GetElement("parameters");
  while (argument_sdf_param) {
    std::string argument = argument_sdf_param->Get<std::string>();  // 获取参数文件路径
    arguments.push_back(RCL_PARAM_FILE_FLAG);  // 添加参数文件标志
    arguments.push_back(argument);             // 添加参数文件路径
    argument_sdf_param = argument_sdf_param->GetNextElement("parameters");  // 获取下一个参数元素
  }

  // 获取控制器管理器节点名称
  std::string controllerManagerNodeName{"controller_manager"};  // 默认控制器管理器名称

  if (sdfPtr->HasElement("controller_manager_name")) {
    controllerManagerNodeName = sdfPtr->GetElement("controller_manager_name")->Get<std::string>();  // 从 SDF 获取自定义名称
  }

  std::string ns = "/";  // 默认命名空间

  // 当没有激活控制模式时是否保持关节位置？
  bool hold_joints = true;  // 默认保持关节
  if (sdfPtr->HasElement("hold_joints")) {
    hold_joints =
      sdfPtr->GetElement("hold_joints")->Get<bool>();  // 从 SDF 获取保持关节配置
  }
  
  // 位置控制比例增益
  double position_proportional_gain = 0.1;  // 默认比例增益
  if (sdfPtr->HasElement("position_proportional_gain")) {
    position_proportional_gain =
      sdfPtr->GetElement("position_proportional_gain")->Get<double>();  // 从 SDF 获取比例增益
  }

  // 处理 ROS 相关配置
  if (sdfPtr->HasElement("ros")) {
    sdf::ElementPtr sdfRos = sdfPtr->GetElement("ros");  // 获取 ROS 配置元素

    // 设置命名空间（如果存在）
    if (sdfRos->HasElement("namespace")) {
      ns = sdfRos->GetElement("namespace")->Get<std::string>();  // 获取命名空间
      // 防止异常：命名空间必须是绝对路径，必须以 '/' 开头
      if (ns.empty() || ns[0] != '/') {
        ns = '/' + ns;  // 确保命名空间以 '/' 开头
      }
    }

    // 从 SDF 获取话题重映射规则列表
    if (sdfRos->HasElement("remapping")) {
      sdf::ElementPtr argument_sdf_remapping = sdfRos->GetElement("remapping");  // 获取重映射元素

      arguments.push_back(RCL_ROS_ARGS_FLAG);  // 添加 ROS 参数标志
      while (argument_sdf_remapping) {
        std::string argument = argument_sdf_remapping->Get<std::string>();  // 获取重映射规则
        arguments.push_back(RCL_REMAP_FLAG);  // 添加重映射标志
        arguments.push_back(argument);        // 添加重映射规则
        argument_sdf_remapping = argument_sdf_remapping->GetNextElement("remapping");  // 获取下一个重映射元素
      }
    }
  }

  // 将参数转换为 C 风格字符串数组
  std::vector<const char *> argv;
  for (const auto & arg : arguments) {
    argv.push_back(reinterpret_cast<const char *>(arg.data()));  // 转换为 C 字符串指针
  }
  
  // 如果 ROS 上下文尚未初始化，则创建默认上下文
  if (!rclcpp::ok()) {
    rclcpp::init(
      static_cast<int>(argv.size()), argv.data(), rclcpp::InitOptions(),
      rclcpp::SignalHandlerOptions::None);  // 初始化 ROS 上下文
  }

  std::string node_name = "gz_ros_control";  // 节点名称

  // 创建 ROS 节点和执行器
  this->dataPtr->node_ = rclcpp::Node::make_shared(node_name, ns);  // 创建共享节点
  this->dataPtr->executor_ = std::make_shared<rclcpp::executors::MultiThreadedExecutor>();  // 创建多线程执行器
  this->dataPtr->executor_->add_node(this->dataPtr->node_);  // 将节点添加到执行器
  
  // 定义执行器旋转函数,用于处理回调
  auto spin = [this]()
    {
      this->dataPtr->executor_->spin();  // 执行器开始旋转处理回调
    };
  // 创建执行器线程
  this->dataPtr->thread_executor_spin_ = std::thread(spin);

  // 输出调试信息,显示正在为哪个模型设置控制器
  RCLCPP_DEBUG_STREAM(
    this->dataPtr->node_->get_logger(), "[Gazebo Sim ROS 2 Control] Setting up controller for [" <<
      model.Name(_ecm) << "] (Entity=" << _entity << ")].");

  // 获取启用的关节列表
  auto enabledJoints = this->dataPtr->GetEnabledJoints(
    _entity,
    _ecm);

  // 如果没有可用关节则返回
  if (enabledJoints.size() == 0) {
    RCLCPP_DEBUG_STREAM(
      this->dataPtr->node_->get_logger(),
      "[Gazebo ROS 2 Control] There are no available Joints.");
    return;
  }

  // 尝试声明hold_joints参数
  try {
    this->dataPtr->node_->declare_parameter("hold_joints", rclcpp::ParameterValue(hold_joints));
  } catch (const rclcpp::exceptions::ParameterAlreadyDeclaredException & e) {
    RCLCPP_ERROR(
      this->dataPtr->node_->get_logger(), "Parameter 'hold_joints' has already been declared, %s",
      e.what());
  } catch (const rclcpp::exceptions::InvalidParametersException & e) {
    RCLCPP_ERROR(
      this->dataPtr->node_->get_logger(), "Parameter 'hold_joints' has invalid name, %s",
      e.what());
  } catch (const rclcpp::exceptions::InvalidParameterValueException & e) {
    RCLCPP_ERROR(
      this->dataPtr->node_->get_logger(), "Parameter 'hold_joints' value is invalid, %s",
      e.what());
  } catch (const rclcpp::exceptions::InvalidParameterTypeException & e) {
    RCLCPP_ERROR(
      this->dataPtr->node_->get_logger(), "Parameter 'hold_joints' value has wrong type, %s",
      e.what());
  }

  // 尝试声明position_proportional_gain参数
  try {
    this->dataPtr->node_->declare_parameter(
      "position_proportional_gain",
      rclcpp::ParameterValue(position_proportional_gain));
  } catch (const rclcpp::exceptions::ParameterAlreadyDeclaredException & e) {
    RCLCPP_ERROR(
      this->dataPtr->node_->get_logger(),
      "Parameter 'position_proportional_gain' has already been declared, %s",
      e.what());
  } catch (const rclcpp::exceptions::InvalidParametersException & e) {
    RCLCPP_ERROR(
      this->dataPtr->node_->get_logger(),
      "Parameter 'position_proportional_gain' has invalid name, %s",
      e.what());
  } catch (const rclcpp::exceptions::InvalidParameterValueException & e) {
    RCLCPP_ERROR(
      this->dataPtr->node_->get_logger(),
      "Parameter 'position_proportional_gain' value is invalid, %s",
      e.what());
  } catch (const rclcpp::exceptions::InvalidParameterTypeException & e) {
    RCLCPP_ERROR(
      this->dataPtr->node_->get_logger(),
      "Parameter 'position_proportional_gain' value has wrong type, %s",
      e.what());
  }

  // 创建资源管理器
  std::unique_ptr<hardware_interface::ResourceManager> resource_manager_ =
    std::make_unique<gz_ros2_control::GZResourceManager>(this->dataPtr->node_, _ecm, enabledJoints);

  // 创建控制器管理器
  RCLCPP_INFO(this->dataPtr->node_->get_logger(), "Loading controller_manager");
  rclcpp::NodeOptions options = controller_manager::get_cm_node_options();
  // 添加节点名称参数
  arguments.push_back("-r");
  arguments.push_back("__node:=" + controllerManagerNodeName);
  // 添加命名空间参数
  arguments.push_back("-r");
  arguments.push_back("__ns:=" + ns);
  // 强制设置use_sim_time参数为true
  arguments.push_back("-p");
  arguments.push_back("use_sim_time:=true");
  options.arguments(arguments);
  // 重置控制器管理器
  this->dataPtr->controller_manager_.reset(
    new controller_manager::ControllerManager(
      std::move(resource_manager_),
      this->dataPtr->executor_,
      controllerManagerNodeName,
      this->dataPtr->node_->get_namespace(), options));
  // 将控制器管理器添加到执行器
  this->dataPtr->executor_->add_node(this->dataPtr->controller_manager_);

  // 获取更新频率并计算控制周期
  this->dataPtr->update_rate = this->dataPtr->controller_manager_->get_update_rate();
  this->dataPtr->control_period_ = rclcpp::Duration(
    std::chrono::duration_cast<std::chrono::nanoseconds>(
      std::chrono::duration<double>(1.0 / static_cast<double>(this->dataPtr->update_rate))));

  // 等待控制器管理器从话题接收机器人描述并初始化资源管理器
  while (!this->dataPtr->controller_manager_->is_resource_manager_initialized()) {
    RCLCPP_WARN(
      this->dataPtr->node_->get_logger(),
      "Waiting RM to load and initialize hardware...");
    std::this_thread::sleep_for(std::chrono::microseconds(2000000));
  }

  // 保存实体ID
  this->dataPtr->entity_ = _entity;
}

//////////////////////////////////////////////////
// 预更新回调函数
void GazeboSimROS2ControlPlugin::PreUpdate(
  const sim::UpdateInfo & _info,
  sim::EntityComponentManager & /*_ecm*/)
{
  // 如果控制器管理器不存在则返回
  if (!this->dataPtr->controller_manager_) {
    return;
  }
  static bool warned{false};
  // 首次检查控制周期与仿真周期的关系
  if (!warned) {
    rclcpp::Duration gazebo_period(_info.dt);

    // 检查控制周期是否小于仿真周期
    if (this->dataPtr->control_period_ < _info.dt) {
      RCLCPP_ERROR_STREAM(
        this->dataPtr->node_->get_logger(),
        "Desired controller update period (" << this->dataPtr->control_period_.seconds() <<
          " s) is faster than the gazebo simulation period (" <<
          gazebo_period.seconds() << " s).");
    } else if (this->dataPtr->control_period_ > gazebo_period) {
      RCLCPP_WARN_STREAM(
        this->dataPtr->node_->get_logger(),
        " Desired controller update period (" << this->dataPtr->control_period_.seconds() <<
          " s) is slower than the gazebo simulation period (" <<
          gazebo_period.seconds() << " s).");
    }
    warned = true;
  }

  // 计算仿真时间和周期
  rclcpp::Time sim_time_ros(std::chrono::duration_cast<std::chrono::nanoseconds>(
      _info.simTime).count(), RCL_ROS_TIME);
  rclcpp::Duration sim_period = sim_time_ros - this->dataPtr->last_update_sim_time_ros_;
  
  // 将命令写入关节,避免低控制频率下关节抖动
  this->dataPtr->controller_manager_->write(sim_time_ros, sim_period);
}

//////////////////////////////////////////////////
// 后更新回调函数
void GazeboSimROS2ControlPlugin::PostUpdate(
  const sim::UpdateInfo & _info,
  const sim::EntityComponentManager & /*_ecm*/)
{
  // 如果控制器管理器不存在则返回
  if (!this->dataPtr->controller_manager_) {
    return;
  }
  // 获取仿真时间和周期
  rclcpp::Time sim_time_ros(std::chrono::duration_cast<std::chrono::nanoseconds>(
      _info.simTime).count(), RCL_ROS_TIME);
  rclcpp::Duration sim_period = sim_time_ros - this->dataPtr->last_update_sim_time_ros_;

  // 当仿真周期大于等于控制周期时更新控制器
  if (sim_period >= this->dataPtr->control_period_) {
    this->dataPtr->last_update_sim_time_ros_ = sim_time_ros;
    auto gz_controller_manager =
      std::dynamic_pointer_cast<gz_ros2_control::GazeboSimSystemInterface>(
      this->dataPtr->controller_manager_);
    // 读取状态并更新控制器
    this->dataPtr->controller_manager_->read(sim_time_ros, sim_period);
    this->dataPtr->controller_manager_->update(sim_time_ros, sim_period);
  }
}
}  // namespace gz_ros2_control

// 注册Gazebo插件
GZ_ADD_PLUGIN(
  gz_ros2_control::GazeboSimROS2ControlPlugin,
  gz::sim::System,
  gz_ros2_control::GazeboSimROS2ControlPlugin::ISystemConfigure,
  gz_ros2_control::GazeboSimROS2ControlPlugin::ISystemPreUpdate,
  gz_ros2_control::GazeboSimROS2ControlPlugin::ISystemPostUpdate)
