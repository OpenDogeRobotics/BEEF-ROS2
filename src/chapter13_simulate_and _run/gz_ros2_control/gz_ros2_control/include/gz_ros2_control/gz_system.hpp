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


#ifndef GZ_ROS2_CONTROL__GZ_SYSTEM_HPP_
#define GZ_ROS2_CONTROL__GZ_SYSTEM_HPP_

#include <map>
#include <memory>
#include <string>
#include <vector>

#include "gz_ros2_control/gz_system_interface.hpp"
#include "rclcpp_lifecycle/state.hpp"
#include "rclcpp_lifecycle/node_interfaces/lifecycle_node_interface.hpp"

namespace gz_ros2_control
{
using CallbackReturn = rclcpp_lifecycle::node_interfaces::LifecycleNodeInterface::CallbackReturn;

// 前向声明
class GazeboSimSystemPrivate;

/**
 * @brief Gazebo 仿真系统类
 * 
 * 这些类必须继承 `gz_ros2_control::GazeboSimSystemInterface`，它实现了
 * 仿真的 `ros2_control` `hardware_interface::SystemInterface`。
 * 
 * 该类提供了 Gazebo 仿真环境与 ROS2 控制系统之间的桥梁，
 * 负责处理关节状态读取、命令写入以及传感器数据管理。
 */
class GazeboSimSystem : public GazeboSimSystemInterface
{
public:
  /**
   * @brief 初始化函数（已弃用）
   * @param info 硬件信息
   * @return 回调返回状态
   * @deprecated 已被新的 on_init 函数替代
   */
  [[deprecated(
  "Replaced by GazeboSimSystem::on_init(const "
  "hardware_interface::HardwareComponentInterfaceParams & params).")]]
  CallbackReturn on_init(const hardware_interface::HardwareInfo & info) override;

  /**
   * @brief 初始化函数
   * @param params 硬件组件接口参数
   * @return 回调返回状态
   */
  CallbackReturn on_init(const hardware_interface::HardwareComponentInterfaceParams & params)
  override;

  /**
   * @brief 配置函数
   * @param previous_state 前一个生命周期状态
   * @return 回调返回状态
   */
  CallbackReturn on_configure(const rclcpp_lifecycle::State & previous_state) override;

  /**
   * @brief 导出状态接口
   * @return 状态接口向量
   */
  std::vector<hardware_interface::StateInterface> export_state_interfaces() override;

  /**
   * @brief 导出命令接口
   * @return 命令接口向量
   */
  std::vector<hardware_interface::CommandInterface> export_command_interfaces() override;

  /**
   * @brief 激活函数
   * @param previous_state 前一个生命周期状态
   * @return 回调返回状态
   */
  CallbackReturn on_activate(const rclcpp_lifecycle::State & previous_state) override;

  /**
   * @brief 停用函数
   * @param previous_state 前一个生命周期状态
   * @return 回调返回状态
   */
  CallbackReturn on_deactivate(const rclcpp_lifecycle::State & previous_state) override;

  /**
   * @brief 执行命令模式切换
   * @param start_interfaces 要启动的接口列表
   * @param stop_interfaces 要停止的接口列表
   * @return 硬件接口返回类型
   */
  hardware_interface::return_type perform_command_mode_switch(
    const std::vector<std::string> & start_interfaces,
    const std::vector<std::string> & stop_interfaces) override;

  /**
   * @brief 读取硬件状态
   * @param time 当前时间
   * @param period 控制周期
   * @return 硬件接口返回类型
   */
  hardware_interface::return_type read(
    const rclcpp::Time & time,
    const rclcpp::Duration & period) override;

  /**
   * @brief 写入硬件命令
   * @param time 当前时间
   * @param period 控制周期
   * @return 硬件接口返回类型
   */
  hardware_interface::return_type write(
    const rclcpp::Time & time,
    const rclcpp::Duration & period) override;

  /**
   * @brief 初始化仿真
   * @param model_nh 模型节点句柄
   * @param joints 关节实体映射
   * @param hardware_info 硬件信息
   * @param _ecm 实体组件管理器
   * @param update_rate 更新频率
   * @return 初始化是否成功
   */
  bool initSim(
    rclcpp::Node::SharedPtr & model_nh,
    std::map<std::string, sim::Entity> & joints,
    const hardware_interface::HardwareInfo & hardware_info,
    sim::EntityComponentManager & _ecm,
    unsigned int update_rate) override;

private:
  /**
   * @brief 注册传感器（目前仅支持 IMU 和力/扭矩传感器）
   * @param hardware_info 硬件信息，从中提取传感器数据
   */
  void registerSensors(
    const hardware_interface::HardwareInfo & hardware_info);

  /// @brief 私有数据类指针
  std::unique_ptr<GazeboSimSystemPrivate> dataPtr;
};

}  // namespace gz_ros2_control

#endif  // GZ_ROS2_CONTROL__GZ_SYSTEM_HPP_
