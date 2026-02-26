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

#include "gz_ros2_control/gz_system.hpp"

#include <gz/msgs/imu.pb.h>
#include <gz/msgs/wrench.pb.h>

#include <array>
#include <cstddef>
#include <limits>
#include <map>
#include <memory>
#include <string>
#include <utility>
#include <vector>

#include <gz/physics/Geometry.hh>
#include <gz/sim/components/AngularVelocity.hh>
#include <gz/sim/components/Imu.hh>
#include <gz/sim/components/ForceTorque.hh>
#include <gz/sim/components/JointAxis.hh>
#include <gz/sim/components/JointForceCmd.hh>
#include <gz/sim/components/JointPosition.hh>
#include <gz/sim/components/JointPositionReset.hh>
#include <gz/sim/components/JointTransmittedWrench.hh>
#include <gz/sim/components/JointType.hh>
#include <gz/sim/components/JointVelocityCmd.hh>
#include <gz/sim/components/JointVelocity.hh>
#include <gz/sim/components/JointVelocityReset.hh>
#include <gz/sim/components/LinearAcceleration.hh>
#include <gz/sim/components/Name.hh>
#include <gz/sim/components/ParentEntity.hh>
#include <gz/sim/components/Pose.hh>
#include <gz/sim/components/Sensor.hh>
#include <gz/transport/Node.hh>
#define GZ_TRANSPORT_NAMESPACE gz::transport::
#define GZ_MSGS_NAMESPACE gz::msgs::

#include <hardware_interface/hardware_info.hpp>
#include <hardware_interface/lexical_casts.hpp>
#include <hardware_interface/types/hardware_interface_type_values.hpp>

/**
 * @brief 关节数据结构体
 * 
 * 该结构体存储了单个关节的所有相关信息，包括状态数据、命令数据和配置信息。
 * 用于在 Gazebo 仿真环境和 ROS2 控制系统之间传递关节信息。
 */
struct jointData
{
  /// \brief 关节名称，对应 URDF 文件中定义的关节名
  std::string name;

  /// \brief 关节类型（旋转、平移等），来自 SDF 定义
  sdf::JointType joint_type;

  /// \brief 关节轴信息，定义关节的运动方向和限制
  sdf::JointAxis joint_axis;

  /// \brief 当前关节位置（弧度或米），从仿真环境读取的实际值
  double joint_position;

  /// \brief 当前关节速度（弧度/秒或米/秒），从仿真环境读取的实际值
  double joint_velocity;

  /// \brief 当前关节力矩或力（牛顿·米或牛顿），从仿真环境读取的实际值
  double joint_effort;

  /// \brief 命令关节位置，控制器发送的目标位置指令
  double joint_position_cmd;

  /// \brief 命令关节速度，控制器发送的目标速度指令
  double joint_velocity_cmd;

  /// \brief 命令关节力矩，控制器发送的目标力矩指令
  double joint_effort_cmd;

  /// \brief 标志关节是否被驱动（具有命令接口）或被动（仅提供状态反馈）
  bool is_actuated;

  /// \brief Gazebo 仿真环境中关节实体的句柄，用于访问仿真数据
  sim::Entity sim_joint;

  /// \brief 在 URDF 中为每个关节定义的控制方法（位置、速度或力矩控制）
  gz_ros2_control::GazeboSimSystemInterface::ControlMethod joint_control_method;
};

/**
 * @brief 力-扭矩传感器数据类
 * 
 * 该类封装了力-扭矩传感器的所有相关信息和操作，包括传感器标识、
 * 数据存储和消息处理回调函数。力-扭矩传感器可以测量施加在关节或
 * 连杆上的三维力和三维扭矩。
 */
class ForceTorqueData
{
public:
  /// \brief 力-扭矩传感器名称，对应 URDF 中定义的传感器名
  std::string name{};

  /// \brief 力-扭矩传感器话题名称，用于订阅 Gazebo 发布的传感器数据
  std::string topicName{};

  /// \brief Gazebo 仿真环境中力-扭矩传感器实体的句柄
  sim::Entity sim_ft_sensors_ = sim::kNullEntity;

  /// \brief 力-扭矩传感器数据数组，存储 [fx, fy, fz, tx, ty, tz]
  /// 前三个元素为三轴力值（牛顿），后三个元素为三轴扭矩值（牛顿·米）
  std::array<double, 6> ft_sensor_data_;

  /// \brief 力-扭矩话题消息回调函数，处理从 Gazebo 接收的传感器数据
  /// @param _msg 包含力和扭矩信息的 Wrench 消息
  void OnForceTorque(const GZ_MSGS_NAMESPACE Wrench & _msg);
};

/**
 * @brief 力-扭矩传感器消息回调函数实现
 * 
 * 该函数处理从 Gazebo 仿真环境接收到的力-扭矩传感器数据，
 * 将 Wrench 消息中的力和扭矩分量提取并存储到内部数据数组中。
 * 
 * @param _msg Gazebo 发布的 Wrench 消息，包含三轴力和三轴扭矩数据
 */
void ForceTorqueData::OnForceTorque(const GZ_MSGS_NAMESPACE Wrench & _msg)
{
  // 提取三轴力分量（牛顿）
  this->ft_sensor_data_[0] = _msg.force().x();  // X轴力
  this->ft_sensor_data_[1] = _msg.force().y();  // Y轴力
  this->ft_sensor_data_[2] = _msg.force().z();  // Z轴力
  
  // 提取三轴扭矩分量（牛顿·米）
  this->ft_sensor_data_[3] = _msg.torque().x(); // X轴扭矩
  this->ft_sensor_data_[4] = _msg.torque().y(); // Y轴扭矩
  this->ft_sensor_data_[5] = _msg.torque().z(); // Z轴扭矩
}

/**
 * @brief IMU（惯性测量单元）传感器数据类
 * 
 * 该类封装了 IMU 传感器的所有相关信息和操作。IMU 传感器可以测量
 * 物体的姿态（四元数）、角速度和线性加速度，是机器人导航和控制
 * 系统中的重要传感器。
 */
class ImuData
{
public:
  /// \brief IMU 传感器名称，对应 URDF 中定义的传感器名
  std::string name{};

  /// \brief IMU 传感器话题名称，用于订阅 Gazebo 发布的传感器数据
  std::string topicName{};

  /// \brief Gazebo 仿真环境中 IMU 传感器实体的句柄
  sim::Entity sim_imu_sensors_ = sim::kNullEntity;

  /// \brief IMU 传感器数据数组，存储 [qx, qy, qz, qw, wx, wy, wz, ax, ay, az]
  /// 前4个元素为四元数姿态，中间3个为角速度（弧度/秒），后3个为线性加速度（米/秒²）
  std::array<double, 10> imu_sensor_data_;

  /// \brief IMU 话题消息回调函数，处理从 Gazebo 接收的传感器数据
  /// @param _msg 包含姿态、角速度和线性加速度信息的 IMU 消息
  void OnIMU(const GZ_MSGS_NAMESPACE IMU & _msg);
};

/**
 * @brief IMU 传感器消息回调函数实现
 * 
 * 该函数处理从 Gazebo 仿真环境接收到的 IMU 传感器数据，
 * 将 IMU 消息中的姿态、角速度和线性加速度分量提取并存储到内部数据数组中。
 * 
 * @param _msg Gazebo 发布的 IMU 消息，包含完整的惯性测量数据
 */
void ImuData::OnIMU(const GZ_MSGS_NAMESPACE IMU & _msg)
{
  // 提取四元数姿态分量 (x, y, z, w)
  this->imu_sensor_data_[0] = _msg.orientation().x(); // 四元数 X 分量
  this->imu_sensor_data_[1] = _msg.orientation().y(); // 四元数 Y 分量
  this->imu_sensor_data_[2] = _msg.orientation().z(); // 四元数 Z 分量
  this->imu_sensor_data_[3] = _msg.orientation().w(); // 四元数 W 分量
  
  // 提取角速度分量（弧度/秒）
  this->imu_sensor_data_[4] = _msg.angular_velocity().x(); // X轴角速度
  this->imu_sensor_data_[5] = _msg.angular_velocity().y(); // Y轴角速度
  this->imu_sensor_data_[6] = _msg.angular_velocity().z(); // Z轴角速度
  
  // 提取线性加速度分量（米/秒²）
  this->imu_sensor_data_[7] = _msg.linear_acceleration().x(); // X轴加速度
  this->imu_sensor_data_[8] = _msg.linear_acceleration().y(); // Y轴加速度
  this->imu_sensor_data_[9] = _msg.linear_acceleration().z(); // Z轴加速度
}

/**
 * @brief Gazebo 仿真系统私有数据类
 * 
 * 该类包含了 GazeboSimSystem 的所有私有成员变量和内部状态。
 * 它管理着机器人的关节、传感器、接口以及与 Gazebo 仿真环境的通信。
 * 这种设计模式（PIMPL）有助于隐藏实现细节并减少编译依赖。
 */
class gz_ros2_control::GazeboSimSystemPrivate
{
public:
  /// \brief 默认构造函数
  GazeboSimSystemPrivate() = default;

  /// \brief 默认析构函数
  ~GazeboSimSystemPrivate() = default;
  
  /// \brief 机器人的自由度数量，等于可控制关节的总数
  size_t n_dof_;

  /// \brief 上次调用写入方法的 ROS 时间戳，用于计算时间间隔
  rclcpp::Time last_update_sim_time_ros_;

  /// \brief 存储所有关节数据的向量，每个元素包含一个关节的完整信息
  std::vector<struct jointData> joints_;

  /// \brief 存储所有 IMU 传感器数据的向量，使用智能指针管理内存
  std::vector<std::shared_ptr<ImuData>> imus_;

  /// \brief 存储所有力-扭矩传感器数据的向量，使用智能指针管理内存
  std::vector<std::shared_ptr<ForceTorqueData>> ft_sensors_;

  /// \brief 导出到 ROS2 控制框架的状态接口向量，提供传感器数据读取
  std::vector<hardware_interface::StateInterface> state_interfaces_;

  /// \brief 导出到 ROS2 控制框架的命令接口向量，接收控制器指令
  std::vector<hardware_interface::CommandInterface> command_interfaces_;

  /// \brief Gazebo 实体组件管理器指针，用于访问仿真世界中的实体和组件
  /// 注意：ECM 只能在特定的回调函数中安全访问，否则可能导致程序崩溃
  sim::EntityComponentManager * ecm;

  /// \brief 控制器更新频率（Hz），决定控制循环的执行频率
  unsigned int update_rate;

  /// \brief Gazebo 传输层通信节点，用于订阅和发布传感器数据
  GZ_TRANSPORT_NAMESPACE Node node;

  /// \brief 位置控制的比例增益，用于将位置误差转换为速度命令
  /// 仅在位置控制模式下使用，值越大响应越快但可能不稳定
  double position_proportional_gain_;

  /// \brief 关节保持标志，当没有激活的控制模式时是否保持关节位置
  /// true: 保持当前位置，false: 允许关节自由运动
  bool hold_joints_ = true;
};

namespace gz_ros2_control
{

/**
 * @brief 初始化 Gazebo 仿真系统
 * 
 * 该函数是 GazeboSimSystem 的核心初始化方法，负责设置所有必要的组件和参数。
 * 它解析硬件配置信息，初始化关节数据结构，配置传感器，并建立与 Gazebo
 * 仿真环境的连接。这个函数在系统启动时被调用一次。
 * 
 * @param model_nh ROS2 节点的共享指针，用于参数获取和日志输出
 * @param enableJoints 从 Gazebo 模型中提取的可用关节映射表（关节名 -> 实体ID）
 * @param hardware_info 从 URDF/XACRO 文件解析的硬件接口配置信息
 * @param _ecm Gazebo 实体组件管理器的引用，用于访问仿真世界数据
 * @param update_rate 控制循环的更新频率（Hz）
 * @return bool 初始化成功返回 true，失败返回 false
 */
bool GazeboSimSystem::initSim(
  rclcpp::Node::SharedPtr & model_nh,
  std::map<std::string, sim::Entity> & enableJoints,
  const hardware_interface::HardwareInfo & hardware_info,
  sim::EntityComponentManager & _ecm,
  unsigned int update_rate)
{
  // 创建私有数据对象，使用智能指针管理内存
  this->dataPtr = std::make_unique<GazeboSimSystemPrivate>();
  // 初始化上次更新时间为零时刻
  this->dataPtr->last_update_sim_time_ros_ = rclcpp::Time();

  // 保存 ROS2 节点句柄，用于后续的参数访问和日志输出
  this->nh_ = model_nh;
  // 保存实体组件管理器指针，用于访问 Gazebo 仿真数据
  this->dataPtr->ecm = &_ecm;
  // 从硬件信息中获取关节数量，确定机器人的自由度
  this->dataPtr->n_dof_ = hardware_info.joints.size();

  // 设置控制循环的更新频率
  this->dataPtr->update_rate = update_rate;

  // 尝试从 ROS2 参数服务器获取 hold_joints 参数
  // 该参数决定当没有激活控制模式时是否保持关节位置
  try {
    this->dataPtr->hold_joints_ = this->nh_->get_parameter("hold_joints").as_bool();
  } catch (rclcpp::exceptions::ParameterUninitializedException & ex) {
    // 参数未初始化，使用默认值并记录错误
    RCLCPP_ERROR(
      this->nh_->get_logger(),
      "Parameter 'hold_joints' not initialized, with error %s", ex.what());
    RCLCPP_WARN_STREAM(
      this->nh_->get_logger(), "Using default value: " << this->dataPtr->hold_joints_);
  } catch (rclcpp::exceptions::ParameterNotDeclaredException & ex) {
    // 参数未声明，使用默认值并记录错误
    RCLCPP_ERROR(
      this->nh_->get_logger(),
      "Parameter 'hold_joints' not declared, with error %s", ex.what());
    RCLCPP_WARN_STREAM(
      this->nh_->get_logger(), "Using default value: " << this->dataPtr->hold_joints_);
  } catch (rclcpp::ParameterTypeException & ex) {
    // 参数类型错误，使用默认值并记录错误
    RCLCPP_ERROR(
      this->nh_->get_logger(),
      "Parameter 'hold_joints' has wrong type: %s", ex.what());
    RCLCPP_WARN_STREAM(
      this->nh_->get_logger(), "Using default value: " << this->dataPtr->hold_joints_);
  }
  // 输出最终使用的 hold_joints 参数值用于调试
  RCLCPP_DEBUG_STREAM(
    this->nh_->get_logger(), "hold_joints (system): " << this->dataPtr->hold_joints_ << std::endl);


  // 输出调试信息：显示检测到的自由度数量
  RCLCPP_DEBUG(this->nh_->get_logger(), "n_dof_ %lu", this->dataPtr->n_dof_);

  // 根据自由度数量调整关节数据向量的大小
  this->dataPtr->joints_.resize(this->dataPtr->n_dof_);

  // 尝试从参数服务器获取位置控制的比例增益参数
  // 该参数用于位置控制模式下将位置误差转换为速度命令
  try {
    this->dataPtr->position_proportional_gain_ =
      this->nh_->get_parameter("position_proportional_gain").as_double();
  } catch (rclcpp::exceptions::ParameterUninitializedException & ex) {
    // 参数未初始化，使用默认值
    RCLCPP_ERROR(
      this->nh_->get_logger(),
      "Parameter 'position_proportional_gain' not initialized, with error %s", ex.what());
    RCLCPP_WARN_STREAM(
      this->nh_->get_logger(),
      "Using default value: " << this->dataPtr->position_proportional_gain_);
  } catch (rclcpp::exceptions::ParameterNotDeclaredException & ex) {
    // 参数未声明，使用默认值
    RCLCPP_ERROR(
      this->nh_->get_logger(),
      "Parameter 'position_proportional_gain' not declared, with error %s", ex.what());
    RCLCPP_WARN_STREAM(
      this->nh_->get_logger(),
      "Using default value: " << this->dataPtr->position_proportional_gain_);
  } catch (rclcpp::ParameterTypeException & ex) {
    // 参数类型错误，使用默认值
    RCLCPP_ERROR(
      this->nh_->get_logger(),
      "Parameter 'position_proportional_gain' has wrong type: %s", ex.what());
    RCLCPP_WARN_STREAM(
      this->nh_->get_logger(),
      "Using default value: " << this->dataPtr->position_proportional_gain_);
  }

  // 输出最终设置的位置比例增益值
  RCLCPP_INFO_STREAM(
    this->nh_->get_logger(),
    "The position_proportional_gain has been set to: " <<
      this->dataPtr->position_proportional_gain_);

  // 检查是否有可用的关节，如果没有则初始化失败
  if (this->dataPtr->n_dof_ == 0) {
    RCLCPP_ERROR_STREAM(this->nh_->get_logger(), "There is no joint available");
    return false;
  }

  // 遍历所有关节，逐个进行初始化配置
  for (unsigned int j = 0; j < this->dataPtr->n_dof_; j++) {
    // 获取当前关节的硬件信息引用
    auto & joint_info = hardware_info.joints[j];
    // 提取关节名称并存储到关节数据结构中
    std::string joint_name = this->dataPtr->joints_[j].name = joint_info.name;

    // 在 Gazebo 模型的可用关节列表中查找当前关节
    auto it_joint = enableJoints.find(joint_name);
    if (it_joint == enableJoints.end()) {
      // 如果在 Gazebo 模型中找不到该关节，跳过并发出警告
      RCLCPP_WARN_STREAM(
        this->nh_->get_logger(), "Skipping joint in the URDF named '" << joint_name <<
          "' which is not in the gazebo model.");
      continue;
    }

    // 获取 Gazebo 仿真环境中的关节实体句柄
    sim::Entity simjoint = enableJoints[joint_name];
    this->dataPtr->joints_[j].sim_joint = simjoint;
    // 从 ECM 中获取关节类型信息（旋转关节、平移关节等）
    this->dataPtr->joints_[j].joint_type = _ecm.Component<sim::components::JointType>(
      simjoint)->Data();
    // 从 ECM 中获取关节轴信息（运动方向、限制等）
    this->dataPtr->joints_[j].joint_axis = _ecm.Component<sim::components::JointAxis>(
      simjoint)->Data();

    // 检查并创建关节位置组件（如果不存在）
    // 该组件用于存储和访问关节的当前位置信息
    if (!_ecm.EntityHasComponentType(
        simjoint,
        sim::components::JointPosition().TypeId()))
    {
      _ecm.CreateComponent(simjoint, sim::components::JointPosition());
    }

    // 检查并创建关节速度组件（如果不存在）
    // 该组件用于存储和访问关节的当前速度信息
    if (!_ecm.EntityHasComponentType(
        simjoint,
        sim::components::JointVelocity().TypeId()))
    {
      _ecm.CreateComponent(simjoint, sim::components::JointVelocity());
    }

    // 检查并创建关节传递扭矩组件（如果不存在）
    // 该组件用于存储关节传递的力和扭矩信息
    if (!_ecm.EntityHasComponentType(
        simjoint,
        sim::components::JointTransmittedWrench().TypeId()))
    {
      _ecm.CreateComponent(simjoint, sim::components::JointTransmittedWrench());
    }

    // 接受该关节并继续配置，输出加载信息
    RCLCPP_INFO_STREAM(this->nh_->get_logger(), "Loading joint: " << joint_name);

    // 检查当前关节是否为模拟关节（mimic joint）
    // 模拟关节会根据其他关节的运动按比例和偏移量进行运动
    auto it = std::find_if(
      hardware_info.mimic_joints.begin(),
      hardware_info.mimic_joints.end(),
      [j](const hardware_interface::MimicJoint & mj) {
        return mj.joint_index == j;
      });

    // 如果找到模拟关节配置，输出相关信息
    if (it != hardware_info.mimic_joints.end()) {
      RCLCPP_INFO_STREAM(
        this->nh_->get_logger(),
        "Joint '" << joint_name << "'is mimicking joint '" <<
          this->dataPtr->joints_[it->mimicked_joint_index].name <<
          "' with multiplier: " << it->multiplier << " and offset: " << it->offset);
    }

    // 输出关节状态接口配置信息
    RCLCPP_INFO_STREAM(this->nh_->get_logger(), "\tState:");

    // 定义 Lambda 函数用于获取接口的初始值
    // 该函数从配置中解析初始值字符串并转换为数值
    auto get_initial_value =
      [this, joint_name](const hardware_interface::InterfaceInfo & interface_info) {
        double initial_value{0.0};  // 默认初始值为 0.0
        if (!interface_info.initial_value.empty()) {
          try {
            // 尝试将字符串转换为浮点数
            initial_value = hardware_interface::stod(interface_info.initial_value);
            RCLCPP_INFO(this->nh_->get_logger(), "\t\t\t found initial value: %f", initial_value);
          } catch (std::invalid_argument &) {
            // 转换失败时输出错误信息并抛出异常
            RCLCPP_ERROR_STREAM(
              this->nh_->get_logger(),
              "Failed converting initial_value string to real number for the joint "
                << joint_name
                << " and state interface " << interface_info.name
                << ". Actual value of parameter: " << interface_info.initial_value
                << ". Initial value will be set to 0.0");
            throw std::invalid_argument("Failed converting initial_value string");
          }
        }
        return initial_value;
      };

    // 初始化关节状态的初始值变量（使用 NaN 表示未设置）
    double initial_position = std::numeric_limits<double>::quiet_NaN();
    double initial_velocity = std::numeric_limits<double>::quiet_NaN();
    double initial_effort = std::numeric_limits<double>::quiet_NaN();

    // 注册关节的状态接口句柄
    // 遍历该关节配置的所有状态接口
    for (unsigned int i = 0; i < joint_info.state_interfaces.size(); ++i) {
      // 处理位置状态接口
      if (joint_info.state_interfaces[i].name == "position") {
        RCLCPP_INFO_STREAM(this->nh_->get_logger(), "\t\t position");
        // 创建位置状态接口，将其与关节位置数据关联
        this->dataPtr->state_interfaces_.emplace_back(
          joint_name,
          hardware_interface::HW_IF_POSITION,
          &this->dataPtr->joints_[j].joint_position);
        // 获取并设置位置的初始值
        initial_position = get_initial_value(joint_info.state_interfaces[i]);
        this->dataPtr->joints_[j].joint_position = initial_position;
      }
      // 处理速度状态接口
      if (joint_info.state_interfaces[i].name == "velocity") {
        RCLCPP_INFO_STREAM(this->nh_->get_logger(), "\t\t velocity");
        // 创建速度状态接口，将其与关节速度数据关联
        this->dataPtr->state_interfaces_.emplace_back(
          joint_name,
          hardware_interface::HW_IF_VELOCITY,
          &this->dataPtr->joints_[j].joint_velocity);
        // 获取并设置速度的初始值
        initial_velocity = get_initial_value(joint_info.state_interfaces[i]);
        this->dataPtr->joints_[j].joint_velocity = initial_velocity;
      }
      // 处理努力（力矩）状态接口
      if (joint_info.state_interfaces[i].name == "effort") {
        RCLCPP_INFO_STREAM(this->nh_->get_logger(), "\t\t effort");
        // 创建努力状态接口，将其与关节努力数据关联
        this->dataPtr->state_interfaces_.emplace_back(
          joint_name,
          hardware_interface::HW_IF_EFFORT,
          &this->dataPtr->joints_[j].joint_effort);
        // 获取并设置努力的初始值
        initial_effort = get_initial_value(joint_info.state_interfaces[i]);
        this->dataPtr->joints_[j].joint_effort = initial_effort;
      }
    }

    // 输出关节命令接口配置信息
    RCLCPP_INFO_STREAM(this->nh_->get_logger(), "\tCommand:");

    // 注册关节的命令接口句柄
    // 遍历该关节配置的所有命令接口
    for (unsigned int i = 0; i < joint_info.command_interfaces.size(); ++i) {
      // 处理位置命令接口
      if (joint_info.command_interfaces[i].name == "position") {
        RCLCPP_INFO_STREAM(this->nh_->get_logger(), "\t\t position");
        // 创建位置命令接口，将其与关节位置命令数据关联
        this->dataPtr->command_interfaces_.emplace_back(
          joint_name,
          hardware_interface::HW_IF_POSITION,
          &this->dataPtr->joints_[j].joint_position_cmd);
        // 如果有有效的初始位置值，则设置为命令的初始值
        if (!std::isnan(initial_position)) {
          this->dataPtr->joints_[j].joint_position_cmd = initial_position;
        }
      // 处理速度命令接口
      } else if (joint_info.command_interfaces[i].name == "velocity") {
        RCLCPP_INFO_STREAM(this->nh_->get_logger(), "\t\t velocity");
        // 创建速度命令接口，将其与关节速度命令数据关联
        this->dataPtr->command_interfaces_.emplace_back(
          joint_name,
          hardware_interface::HW_IF_VELOCITY,
          &this->dataPtr->joints_[j].joint_velocity_cmd);
        // 如果有有效的初始速度值，则设置为命令的初始值
        if (!std::isnan(initial_velocity)) {
          this->dataPtr->joints_[j].joint_velocity_cmd = initial_velocity;
        }
      // 处理努力（力矩）命令接口
      } else if (joint_info.command_interfaces[i].name == "effort") {
        RCLCPP_INFO_STREAM(this->nh_->get_logger(), "\t\t effort");
        // 创建努力命令接口，将其与关节努力命令数据关联
        this->dataPtr->command_interfaces_.emplace_back(
          joint_name,
          hardware_interface::HW_IF_EFFORT,
          &this->dataPtr->joints_[j].joint_effort_cmd);
        // 如果有有效的初始努力值，则设置为命令的初始值
        if (!std::isnan(initial_effort)) {
          this->dataPtr->joints_[j].joint_effort_cmd = initial_effort;
        }
      }
      // 无论是否存在命令接口，如果定义了初始值都要设置
      // 设置关节位置的初始值并在仿真中创建位置重置组件
      if (!std::isnan(initial_position)) {
        this->dataPtr->joints_[j].joint_position = initial_position;
        this->dataPtr->ecm->CreateComponent(
          this->dataPtr->joints_[j].sim_joint,
          sim::components::JointPositionReset({initial_position}));
      }
      // 设置关节速度的初始值并在仿真中创建速度重置组件
      if (!std::isnan(initial_velocity)) {
        this->dataPtr->joints_[j].joint_velocity = initial_velocity;
        this->dataPtr->ecm->CreateComponent(
          this->dataPtr->joints_[j].sim_joint,
          sim::components::JointVelocityReset({initial_velocity}));
      }
    }

    // 检查关节是否为主动关节（有命令接口）还是被动关节
    this->dataPtr->joints_[j].is_actuated = (joint_info.command_interfaces.size() > 0);
  }

  // 注册传感器
  registerSensors(hardware_info);

  return true;
}

/**
 * @brief 注册传感器接口
 * @param hardware_info 硬件信息，包含传感器配置
 * 
 * 该函数负责初始化和注册所有配置的传感器，包括 IMU 和力/扭矩传感器
 */
void GazeboSimSystem::registerSensors(
  const hardware_interface::HardwareInfo & hardware_info)
{
  // 收集 Gazebo 传感器句柄
  size_t n_sensors = hardware_info.sensors.size();
  std::vector<hardware_interface::ComponentInfo> sensor_components_;

  // 遍历所有传感器配置，收集组件信息
  for (unsigned int j = 0; j < n_sensors; j++) {
    hardware_interface::ComponentInfo component = hardware_info.sensors[j];
    sensor_components_.push_back(component);
  }
  // 传感器注册分为两个步骤：计算传感器数量和类型，然后关联接口
  // 这样我们只需要调整一次存储数据的结构大小，并且可以安全地使用指向结构的指针

  // 遍历所有 IMU 传感器实体
  this->dataPtr->ecm->Each<sim::components::Imu,
    sim::components::Name>(
    [&](const sim::Entity & _entity,
    const sim::components::Imu *,
    const sim::components::Name * _name) -> bool
    {
      // 创建 IMU 数据对象
      auto imuData = std::make_shared<ImuData>();
      RCLCPP_INFO_STREAM(this->nh_->get_logger(), "Loading sensor: " << _name->Data());

      // 获取传感器话题组件信息
      auto sensorTopicComp = this->dataPtr->ecm->Component<
        sim::components::SensorTopic>(_entity);
      if (sensorTopicComp) {
        RCLCPP_INFO_STREAM(this->nh_->get_logger(), "Topic name: " << sensorTopicComp->Data());
      }

      // 输出传感器状态接口信息
      RCLCPP_INFO_STREAM(
        this->nh_->get_logger(), "\tState:");
      // 设置 IMU 数据的名称和仿真实体
      imuData->name = _name->Data();
      imuData->sim_imu_sensors_ = _entity;

      // 在传感器组件列表中查找匹配的组件配置
      hardware_interface::ComponentInfo component;
      for (auto & comp : sensor_components_) {
        if (comp.name == _name->Data()) {
          component = comp;
        }
      }

      // 定义 IMU 接口名称到数据数组索引的映射
      // 用于将不同的 IMU 数据类型映射到正确的存储位置
      static const std::map<std::string, size_t> interface_name_map = {
        {"orientation.x", 0},     // 四元数方向 x 分量
        {"orientation.y", 1},     // 四元数方向 y 分量
        {"orientation.z", 2},     // 四元数方向 z 分量
        {"orientation.w", 3},     // 四元数方向 w 分量
        {"angular_velocity.x", 4}, // 角速度 x 分量
        {"angular_velocity.y", 5}, // 角速度 y 分量
        {"angular_velocity.z", 6}, // 角速度 z 分量
        {"linear_acceleration.x", 7}, // 线性加速度 x 分量
        {"linear_acceleration.y", 8}, // 线性加速度 y 分量
        {"linear_acceleration.z", 9}, // 线性加速度 z 分量
      };

      // 遍历该 IMU 传感器的所有状态接口
      for (const auto & state_interface : component.state_interfaces) {
        RCLCPP_INFO_STREAM(this->nh_->get_logger(), "\t\t " << state_interface.name);

        // 根据接口名称获取对应的数据索引
        size_t data_index = interface_name_map.at(state_interface.name);
        // 创建状态接口并将其与 IMU 数据数组的相应位置关联
        this->dataPtr->state_interfaces_.emplace_back(
          imuData->name,
          state_interface.name,
          &imuData->imu_sensor_data_[data_index]);
      }
      // 将配置好的 IMU 数据对象添加到 IMU 列表中
      this->dataPtr->imus_.push_back(imuData);
      return true;
    });

  // 遍历所有力/扭矩传感器实体
  this->dataPtr->ecm->Each<sim::components::ForceTorque,
    sim::components::Name>(
    [&](const sim::Entity & _entity,
    const sim::components::ForceTorque *,
    const sim::components::Name * _name) -> bool
    {
      // 创建力/扭矩数据对象
      auto ftData = std::make_shared<ForceTorqueData>();
      RCLCPP_INFO_STREAM(this->nh_->get_logger(), "Loading sensor: " << _name->Data());

      auto sensorTopicComp = this->dataPtr->ecm->Component<
        sim::components::SensorTopic>(_entity);
      if (sensorTopicComp) {
        RCLCPP_INFO_STREAM(this->nh_->get_logger(), "Topic name: " << sensorTopicComp->Data());
      }

      // 输出传感器状态接口信息
      RCLCPP_INFO_STREAM(
        this->nh_->get_logger(), "\tState:");
      // 设置力/扭矩数据的名称和仿真实体
      ftData->name = _name->Data();
      ftData->sim_ft_sensors_ = _entity;

      // 在传感器组件列表中查找匹配的组件配置
      hardware_interface::ComponentInfo component;
      for (auto & comp : sensor_components_) {
        if (comp.name == _name->Data()) {
          component = comp;
        }
      }

      // 定义力/扭矩接口名称到数据数组索引的映射
      // 用于将不同的力/扭矩数据类型映射到正确的存储位置
      static const std::map<std::string, size_t> interface_name_map = {
        {"force.x", 0},   // 力的 x 分量
        {"force.y", 1},   // 力的 y 分量
        {"force.z", 2},   // 力的 z 分量
        {"torque.x", 3},  // 扭矩的 x 分量
        {"torque.y", 4},  // 扭矩的 y 分量
        {"torque.z", 5},  // 扭矩的 z 分量
      };

      // 遍历该力/扭矩传感器的所有状态接口
      for (const auto & state_interface : component.state_interfaces) {
        RCLCPP_INFO_STREAM(this->nh_->get_logger(), "\t\t " << state_interface.name);

        // 根据接口名称获取对应的数据索引
        size_t data_index = interface_name_map.at(state_interface.name);
        // 创建状态接口并将其与力/扭矩数据数组的相应位置关联
        this->dataPtr->state_interfaces_.emplace_back(
          ftData->name,
          state_interface.name,
          &ftData->ft_sensor_data_[data_index]);
      }
      // 将配置好的力/扭矩数据对象添加到传感器列表中
      this->dataPtr->ft_sensors_.push_back(ftData);
      return true;
    });
}

/**
 * @brief 系统初始化函数（使用硬件信息）
 * @param info 硬件接口信息
 * @return 回调返回状态
 * 
 * 该函数是硬件接口生命周期的初始化阶段，用于基本的系统初始化
 */
CallbackReturn
GazeboSimSystem::on_init(const hardware_interface::HardwareInfo & info)
{
  // 调用基类的初始化函数
  if (hardware_interface::SystemInterface::on_init(info) !=
    CallbackReturn::SUCCESS)
  {
    return CallbackReturn::ERROR;
  }
  return CallbackReturn::SUCCESS;
}

/**
 * @brief 系统初始化函数（使用组件接口参数）
 * @param params 硬件组件接口参数
 * @return 回调返回状态
 * 
 * 该函数是硬件接口生命周期的初始化阶段的重载版本
 */
CallbackReturn
GazeboSimSystem::on_init(const hardware_interface::HardwareComponentInterfaceParams & params)
{
  // 调用基类的初始化函数
  if (hardware_interface::SystemInterface::on_init(params) !=
    CallbackReturn::SUCCESS)
  {
    return CallbackReturn::ERROR;
  }
  return CallbackReturn::SUCCESS;
}

/**
 * @brief 系统配置函数
 * @param previous_state 前一个生命周期状态
 * @return 回调返回状态
 * 
 * 该函数在硬件接口生命周期的配置阶段被调用
 */
CallbackReturn GazeboSimSystem::on_configure(
  const rclcpp_lifecycle::State & /*previous_state*/)
{
  RCLCPP_INFO(
    this->nh_->get_logger(), "System Successfully configured!");

  return CallbackReturn::SUCCESS;
}

/**
 * @brief 导出状态接口
 * @return 状态接口向量
 * 
 * 该函数返回系统中所有可用的状态接口，供控制器管理器使用
 */
std::vector<hardware_interface::StateInterface>
GazeboSimSystem::export_state_interfaces()
{
  return std::move(this->dataPtr->state_interfaces_);
}

/**
 * @brief 导出命令接口
 * @return 命令接口向量
 * 
 * 该函数返回系统中所有可用的命令接口，供控制器管理器使用
 */
std::vector<hardware_interface::CommandInterface>
GazeboSimSystem::export_command_interfaces()
{
  return std::move(this->dataPtr->command_interfaces_);
}

/**
 * @brief 系统激活函数
 * @param previous_state 前一个生命周期状态
 * @return 回调返回状态
 * 
 * 该函数在硬件接口生命周期的激活阶段被调用
 */
CallbackReturn GazeboSimSystem::on_activate(const rclcpp_lifecycle::State & previous_state)
{
  return CallbackReturn::SUCCESS;
  return hardware_interface::SystemInterface::on_activate(previous_state);
}

/**
 * @brief 系统停用函数
 * @param previous_state 前一个生命周期状态
 * @return 回调返回状态
 * 
 * 该函数在硬件接口生命周期的停用阶段被调用
 */
CallbackReturn GazeboSimSystem::on_deactivate(const rclcpp_lifecycle::State & previous_state)
{
  return CallbackReturn::SUCCESS;
  return hardware_interface::SystemInterface::on_deactivate(previous_state);
}

/**
 * @brief 读取硬件状态数据
 * @param time 当前时间戳
 * @param period 控制周期
 * @return 硬件接口返回类型
 * 
 * 该函数从 Gazebo 仿真环境中读取关节状态和传感器数据
 */
hardware_interface::return_type GazeboSimSystem::read(
  const rclcpp::Time & /*time*/,
  const rclcpp::Duration & /*period*/)
{
  // 遍历所有关节，读取状态数据
  for (unsigned int i = 0; i < this->dataPtr->joints_.size(); ++i) {
    if (this->dataPtr->joints_[i].sim_joint == sim::kNullEntity) {
      continue; // 跳过无效关节
    }

    // 获取关节速度
    const auto * jointVelocity =
      this->dataPtr->ecm->Component<sim::components::JointVelocity>(
      this->dataPtr->joints_[i].sim_joint);

    // 通过关节传递扭矩获取关节力
    const auto * jointWrench =
      this->dataPtr->ecm->Component<sim::components::JointTransmittedWrench>(
      this->dataPtr->joints_[i].sim_joint);

    // 获取关节位置
    const auto * jointPositions =
      this->dataPtr->ecm->Component<sim::components::JointPosition>(
      this->dataPtr->joints_[i].sim_joint);

    // 更新关节位置和速度数据
    this->dataPtr->joints_[i].joint_position = jointPositions->Data()[0];
    this->dataPtr->joints_[i].joint_velocity = jointVelocity->Data()[0];
    
    // 根据关节类型获取力或扭矩
    gz::physics::Vector3d force_or_torque;
    if (this->dataPtr->joints_[i].joint_type == sdf::JointType::PRISMATIC) {
      // 移动关节：获取力分量
      force_or_torque = {jointWrench->Data().force().x(),
        jointWrench->Data().force().y(), jointWrench->Data().force().z()};
    } else {  // REVOLUTE and CONTINUOUS
      // 旋转关节：获取扭矩分量
      force_or_torque = {jointWrench->Data().torque().x(),
        jointWrench->Data().torque().y(), jointWrench->Data().torque().z()};
    }
    // 计算沿关节轴的标量努力值
    this->dataPtr->joints_[i].joint_effort = force_or_torque.dot(
      gz::physics::Vector3d{this->dataPtr->joints_[i].joint_axis.Xyz()[0],
        this->dataPtr->joints_[i].joint_axis.Xyz()[1],
        this->dataPtr->joints_[i].joint_axis.Xyz()[2]});
  }

  // 处理 IMU 传感器数据
  for (unsigned int i = 0; i < this->dataPtr->imus_.size(); ++i) {
    if (this->dataPtr->imus_[i]->topicName.empty()) {
      // 获取传感器话题组件
      auto sensorTopicComp = this->dataPtr->ecm->Component<
        sim::components::SensorTopic>(this->dataPtr->imus_[i]->sim_imu_sensors_);
      if (sensorTopicComp) {
        // 设置话题名称并订阅
        this->dataPtr->imus_[i]->topicName = sensorTopicComp->Data();
        RCLCPP_INFO_STREAM(
          this->nh_->get_logger(), "IMU " << this->dataPtr->imus_[i]->name <<
            " has a topic name: " << sensorTopicComp->Data());

        // 订阅 IMU 数据话题
        this->dataPtr->node.Subscribe(
          this->dataPtr->imus_[i]->topicName, &ImuData::OnIMU,
          this->dataPtr->imus_[i].get());
      }
    }
  }

  // 处理力/扭矩传感器数据
  for (unsigned int i = 0; i < this->dataPtr->ft_sensors_.size(); ++i) {
    if (this->dataPtr->ft_sensors_[i]->topicName.empty()) {
      // 获取传感器话题组件
      auto sensorTopicComp = this->dataPtr->ecm->Component<
        sim::components::SensorTopic>(this->dataPtr->ft_sensors_[i]->sim_ft_sensors_);
      if (sensorTopicComp) {
        // 设置话题名称并订阅
        this->dataPtr->ft_sensors_[i]->topicName = sensorTopicComp->Data();
        RCLCPP_INFO_STREAM(
          this->nh_->get_logger(), "ForceTorque " << this->dataPtr->ft_sensors_[i]->name <<
            " has a topic name: " << sensorTopicComp->Data());

        // 订阅力/扭矩数据话题
        this->dataPtr->node.Subscribe(
          this->dataPtr->ft_sensors_[i]->topicName, &ForceTorqueData::OnForceTorque,
          this->dataPtr->ft_sensors_[i].get());
      }
    }
  }

  return hardware_interface::return_type::OK;
}

/**
 * @brief 执行命令模式切换
 * @param start_interfaces 要启动的接口列表
 * @param stop_interfaces 要停止的接口列表
 * @return 硬件接口返回类型
 * 
 * 该函数用于在运行时切换关节的控制模式（位置、速度、力矩）
 */
hardware_interface::return_type
GazeboSimSystem::perform_command_mode_switch(
  const std::vector<std::string> & start_interfaces,
  const std::vector<std::string> & stop_interfaces)
{
  // 遍历所有关节进行控制模式切换
  for (unsigned int j = 0; j < this->dataPtr->joints_.size(); j++) {
    // 清除停止接口对应的关节控制方法位
    for (const std::string & interface_name : stop_interfaces) {
      // 清除与停止接口对应的关节控制方法位
      if (interface_name == (this->dataPtr->joints_[j].name + "/" +
        hardware_interface::HW_IF_POSITION))
      {
        // 停止位置控制，保留速度和力矩控制
        this->dataPtr->joints_[j].joint_control_method &=
          static_cast<ControlMethod_>(VELOCITY & EFFORT);
      } else if (interface_name == (this->dataPtr->joints_[j].name + "/" + // NOLINT
        hardware_interface::HW_IF_VELOCITY))
      {
        // 停止速度控制，保留位置和力矩控制
        this->dataPtr->joints_[j].joint_control_method &=
          static_cast<ControlMethod_>(POSITION & EFFORT);
      } else if (interface_name == (this->dataPtr->joints_[j].name + "/" + // NOLINT
        hardware_interface::HW_IF_EFFORT))
      {
        // 停止力矩控制，保留位置和速度控制
        this->dataPtr->joints_[j].joint_control_method &=
          static_cast<ControlMethod_>(POSITION & VELOCITY);
      }
    }

    // 设置与启动接口对应的关节控制方法位
    for (const std::string & interface_name : start_interfaces) {
      if (interface_name == (this->dataPtr->joints_[j].name + "/" +
        hardware_interface::HW_IF_POSITION))
      {
        // 启用位置控制
        this->dataPtr->joints_[j].joint_control_method |= POSITION;
      } else if (interface_name == (this->dataPtr->joints_[j].name + "/" + // NOLINT
        hardware_interface::HW_IF_VELOCITY))
      {
        // 启用速度控制
        this->dataPtr->joints_[j].joint_control_method |= VELOCITY;
      } else if (interface_name == (this->dataPtr->joints_[j].name + "/" + // NOLINT
        hardware_interface::HW_IF_EFFORT))
      {
        // 启用力矩控制
        this->dataPtr->joints_[j].joint_control_method |= EFFORT;
      }
    }
  }

  return hardware_interface::return_type::OK;
}

/**
 * @brief 写入硬件命令数据
 * @param time 当前时间戳
 * @param period 控制周期
 * @return 硬件接口返回类型
 * 
 * 该函数将控制命令写入 Gazebo 仿真环境
 */
hardware_interface::return_type GazeboSimSystem::write(
  const rclcpp::Time & /*time*/,
  const rclcpp::Duration & /*period*/)
{
  // 遍历所有关节，写入控制命令
  for (unsigned int i = 0; i < this->dataPtr->joints_.size(); ++i) {
    if (this->dataPtr->joints_[i].sim_joint == sim::kNullEntity) {
      continue; // 跳过无效关节
    }

    // 速度控制模式
    if (this->dataPtr->joints_[i].joint_control_method & VELOCITY) {
      // 直接设置关节速度命令
      this->dataPtr->ecm->SetComponentData<sim::components::JointVelocityCmd>(
        this->dataPtr->joints_[i].sim_joint,
        {this->dataPtr->joints_[i].joint_velocity_cmd});
    } else if (this->dataPtr->joints_[i].joint_control_method & POSITION) {
      // 位置控制模式：使用 PID 控制器
      // 计算位置误差
      double error;
      error = (this->dataPtr->joints_[i].joint_position -
        this->dataPtr->joints_[i].joint_position_cmd) * this->dataPtr->update_rate;

      // 计算目标速度（比例控制）
      double target_vel = -this->dataPtr->position_proportional_gain_ * error;

      // 获取或创建速度命令组件
      auto vel =
        this->dataPtr->ecm->Component<sim::components::JointVelocityCmd>(
        this->dataPtr->joints_[i].sim_joint);

      if (vel == nullptr) {
        // 创建新的速度命令组件
        this->dataPtr->ecm->CreateComponent(
          this->dataPtr->joints_[i].sim_joint,
          sim::components::JointVelocityCmd({target_vel}));
      } else if (!vel->Data().empty()) {
        // 更新现有速度命令
        vel->Data()[0] = target_vel;
      }
    } else if (this->dataPtr->joints_[i].joint_control_method & EFFORT) {
      // 力矩控制模式
      if (!this->dataPtr->ecm->Component<sim::components::JointForceCmd>(
          this->dataPtr->joints_[i].sim_joint))
      {
        // 创建新的力矩命令组件
        this->dataPtr->ecm->CreateComponent(
          this->dataPtr->joints_[i].sim_joint,
          sim::components::JointForceCmd({0}));
      } else {
        // 更新现有力矩命令
        const auto jointEffortCmd =
          this->dataPtr->ecm->Component<sim::components::JointForceCmd>(
          this->dataPtr->joints_[i].sim_joint);
        *jointEffortCmd = sim::components::JointForceCmd(
          {this->dataPtr->joints_[i].joint_effort_cmd});
      }
    } else if (this->dataPtr->joints_[i].is_actuated && this->dataPtr->hold_joints_) {
      // 回退情况：对驱动关节发送零速度命令（保持位置）
      double target_vel = 0.0;
      auto vel =
        this->dataPtr->ecm->Component<sim::components::JointVelocityCmd>(
        this->dataPtr->joints_[i].sim_joint);

      if (vel == nullptr) {
        // 创建新的速度命令组件
        this->dataPtr->ecm->CreateComponent(
          this->dataPtr->joints_[i].sim_joint,
          sim::components::JointVelocityCmd({target_vel}));
      } else if (!vel->Data().empty()) {
        // 更新现有速度命令为零
        vel->Data()[0] = target_vel;
      } else if (!vel->Data().empty()) {
        vel->Data()[0] = target_vel;
      }
    }
  }

  // 设置所有模拟关节相对于被模拟关节的值
  for (const auto & mimic_joint : this->info_.mimic_joints) {
    // 获取被模拟关节的位置
    double position_mimicked_joint =
      this->dataPtr->ecm->Component<sim::components::JointPosition>(
      this->dataPtr->joints_[mimic_joint.mimicked_joint_index].sim_joint)->Data()[0];

    // 获取模拟关节的当前位置
    double position_mimic_joint =
      this->dataPtr->ecm->Component<sim::components::JointPosition>(
      this->dataPtr->joints_[mimic_joint.joint_index].sim_joint)->Data()[0];

    // 计算位置误差（考虑倍数因子）
    double position_error =
      position_mimic_joint - position_mimicked_joint * mimic_joint.multiplier;

    // 计算速度设定点（比例控制）
    double velocity_sp = (-1.0) * position_error * this->dataPtr->update_rate;

    // 获取或创建模拟关节的速度命令组件
    auto vel =
      this->dataPtr->ecm->Component<sim::components::JointVelocityCmd>(
      this->dataPtr->joints_[mimic_joint.joint_index].sim_joint);

    if (vel == nullptr) {
      // 创建新的速度命令组件
      this->dataPtr->ecm->CreateComponent(
        this->dataPtr->joints_[mimic_joint.joint_index].sim_joint,
        sim::components::JointVelocityCmd({velocity_sp}));
    } else if (!vel->Data().empty()) {
      // 更新现有速度命令
      vel->Data()[0] = velocity_sp;
    }
  }

  return hardware_interface::return_type::OK;
}
}  // namespace gz_ros2_control

#include "pluginlib/class_list_macros.hpp"  // NOLINT
PLUGINLIB_EXPORT_CLASS(
  gz_ros2_control::GazeboSimSystem, gz_ros2_control::GazeboSimSystemInterface)
