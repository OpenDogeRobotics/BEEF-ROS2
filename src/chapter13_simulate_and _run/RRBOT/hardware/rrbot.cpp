// Copyright 2020 ros2_control Development Team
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

// 本文件实现了RRBot机器人的硬件接口
// 这是一个示例性的硬件接口，展示了如何实现ros2_control的SystemInterface

#include "ros2_control_demo_example_1/rrbot.hpp"

#include <chrono>
#include <cmath>
#include <iomanip>
#include <limits>
#include <memory>
#include <sstream>
#include <string>
#include <vector>

#include "hardware_interface/types/hardware_interface_type_values.hpp"
#include "rclcpp/rclcpp.hpp"

namespace ros2_control_demo_example_1
{
// 硬件初始化函数
// 在控制器管理器启动时调用，用于初始化硬件接口
hardware_interface::CallbackReturn RRBotSystemPositionOnlyHardware::on_init(
  const hardware_interface::HardwareInfo & info)
{
  // 首先调用父类的on_init方法进行基础初始化
  if (
    hardware_interface::SystemInterface::on_init(info) !=
    hardware_interface::CallbackReturn::SUCCESS)
  {
    return hardware_interface::CallbackReturn::ERROR;
  }

  // BEGIN: 以下代码仅为示例用途，请不要复制到生产代码中
  // 从硬件参数中读取配置值
  hw_start_sec_ = stod(info_.hardware_parameters["example_param_hw_start_duration_sec"]);  // 启动等待时间（秒）
  hw_stop_sec_ = stod(info_.hardware_parameters["example_param_hw_stop_duration_sec"]);    // 停止等待时间（秒）
  hw_slowdown_ = stod(info_.hardware_parameters["example_param_hw_slowdown"]);          // 减速因子（用于模拟）
  RCLCPP_INFO(get_logger(), "Robot hardware_component update_rate is %dHz", info_.rw_rate);  // 打印更新频率
  // END: 示例代码结束

  // 遍历所有关节，验证接口配置
  for (const hardware_interface::ComponentInfo & joint : info_.joints)
  {
    // RRBotSystemPositionOnly每个关节只有一个状态接口和一个命令接口
    
    // 检查命令接口数量
    if (joint.command_interfaces.size() != 1)
    {
      RCLCPP_FATAL(
        get_logger(), "Joint '%s' has %zu command interfaces found. 1 expected.",
        joint.name.c_str(), joint.command_interfaces.size());
      return hardware_interface::CallbackReturn::ERROR;
    }

    // 检查命令接口类型是否为位置控制
    if (joint.command_interfaces[0].name != hardware_interface::HW_IF_POSITION)
    {
      RCLCPP_FATAL(
        get_logger(), "Joint '%s' have %s command interfaces found. '%s' expected.",
        joint.name.c_str(), joint.command_interfaces[0].name.c_str(),
        hardware_interface::HW_IF_POSITION);
      return hardware_interface::CallbackReturn::ERROR;
    }

    // 检查状态接口数量
    if (joint.state_interfaces.size() != 1)
    {
      RCLCPP_FATAL(
        get_logger(), "Joint '%s' has %zu state interface. 1 expected.", joint.name.c_str(),
        joint.state_interfaces.size());
      return hardware_interface::CallbackReturn::ERROR;
    }

    // 检查状态接口类型是否为位置反馈
    if (joint.state_interfaces[0].name != hardware_interface::HW_IF_POSITION)
    {
      RCLCPP_FATAL(
        get_logger(), "Joint '%s' have %s state interface. '%s' expected.", joint.name.c_str(),
        joint.state_interfaces[0].name.c_str(), hardware_interface::HW_IF_POSITION);
      return hardware_interface::CallbackReturn::ERROR;
    }
  }

  return hardware_interface::CallbackReturn::SUCCESS;
}

// 硬件配置函数
// 在切换到非激活状态后，准备激活前调用
hardware_interface::CallbackReturn RRBotSystemPositionOnlyHardware::on_configure(
  const rclcpp_lifecycle::State & /*previous_state*/)
{
  // BEGIN: 以下代码仅为示例用途，请不要复制到生产代码中
  RCLCPP_INFO(get_logger(), "Configuring ...please wait...");

  // 模拟配置过程的延迟
  for (int i = 0; i < hw_start_sec_; i++)
  {
    rclcpp::sleep_for(std::chrono::seconds(1));  // 休眠1秒
    RCLCPP_INFO(get_logger(), "%.1f seconds left...", hw_start_sec_ - i);
  }
  // END: 示例代码结束

  // 配置硬件时重置所有值
  // 重置所有关节的状态值为0
  for (const auto & [name, descr] : joint_state_interfaces_)
  {
    set_state(name, 0.0);
  }
  // 重置所有关节的命令值为0
  for (const auto & [name, descr] : joint_command_interfaces_)
  {
    set_command(name, 0.0);
  }
  RCLCPP_INFO(get_logger(), "Successfully configured!");

  return hardware_interface::CallbackReturn::SUCCESS;
}

// 硬件激活函数
// 从非激活状态切换到激活状态时调用，此时硬件开始工作
hardware_interface::CallbackReturn RRBotSystemPositionOnlyHardware::on_activate(
  const rclcpp_lifecycle::State & /*previous_state*/)
{
  // BEGIN: 以下代码仅为示例用途，请不要复制到生产代码中
  RCLCPP_INFO(get_logger(), "Activating ...please wait...");

  // 模拟激活过程的延迟
  for (int i = 0; i < hw_start_sec_; i++)
  {
    rclcpp::sleep_for(std::chrono::seconds(1));  // 休眠1秒
    RCLCPP_INFO(get_logger(), "%.1f seconds left...", hw_start_sec_ - i);
  }
  // END: 示例代码结束

  // 启动时命令值应该等于状态值，确保平滑启动
  // 将当前状态值作为初始命令值
  for (const auto & [name, descr] : joint_state_interfaces_)
  {
    set_command(name, get_state(name));
  }

  RCLCPP_INFO(get_logger(), "Successfully activated!");

  return hardware_interface::CallbackReturn::SUCCESS;
}

// 硬件停用函数
// 从激活状态切换到非激活状态时调用，此时硬件停止工作
hardware_interface::CallbackReturn RRBotSystemPositionOnlyHardware::on_deactivate(
  const rclcpp_lifecycle::State & /*previous_state*/)
{
  // BEGIN: 以下代码仅为示例用途，请不要复制到生产代码中
  RCLCPP_INFO(get_logger(), "Deactivating ...please wait...");

  // 模拟停用过程的延迟
  for (int i = 0; i < hw_stop_sec_; i++)
  {
    rclcpp::sleep_for(std::chrono::seconds(1));  // 休眠1秒
    RCLCPP_INFO(get_logger(), "%.1f seconds left...", hw_stop_sec_ - i);
  }

  RCLCPP_INFO(get_logger(), "Successfully deactivated!");
  // END: 示例代码结束

  return hardware_interface::CallbackReturn::SUCCESS;
}

// 读取硬件状态函数
// 定期调用，从硬件读取当前状态（如关节位置）
hardware_interface::return_type RRBotSystemPositionOnlyHardware::read(
  const rclcpp::Time & /*time*/, const rclcpp::Duration & /*period*/)
{
  // BEGIN: 以下代码仅为示例用途，请不要复制到生产代码中
  std::stringstream ss;
  ss << "Reading states:";

  // 遍历所有关节状态接口
  for (const auto & [name, descr] : joint_state_interfaces_)
  {
    // 模拟RRBot的运动：根据命令值逐步更新状态值
    // 使用减速因子模拟真实的物理响应延迟
    auto new_value = get_state(name) + (get_command(name) - get_state(name)) / hw_slowdown_;
    set_state(name, new_value);  // 更新状态值
    
    // 构建日志信息
    ss << std::fixed << std::setprecision(2) << std::endl
       << "\t" << get_state(name) << " for joint '" << name << "'";
  }
  
  // 每500ms打印一次状态信息（限流日志）
  RCLCPP_INFO_THROTTLE(get_logger(), *get_clock(), 500, "%s", ss.str().c_str());
  // END: 示例代码结束

  return hardware_interface::return_type::OK;
}

// 写入硬件命令函数
// 定期调用，将计算得到的命令发送到硬件
hardware_interface::return_type RRBotSystemPositionOnlyHardware::write(
  const rclcpp::Time & /*time*/, const rclcpp::Duration & /*period*/)
{
  // BEGIN: 以下代码仅为示例用途，请不要复制到生产代码中
  std::stringstream ss;
  ss << "Writing commands:";

  // 遍历所有关节命令接口
  for (const auto & [name, descr] : joint_command_interfaces_)
  {
    // 模拟向硬件发送命令
    // 在实际硬件中，这里应该通过总线（如CAN、EtherCAT等）发送命令
    ss << std::fixed << std::setprecision(2) << std::endl
       << "\t" << get_command(name) << " for joint '" << name << "'";
  }
  
  // 每500ms打印一次命令信息（限流日志）
  RCLCPP_INFO_THROTTLE(get_logger(), *get_clock(), 500, "%s", ss.str().c_str());
  // END: 示例代码结束

  return hardware_interface::return_type::OK;
}

}  // namespace ros2_control_demo_example_1

#include "pluginlib/class_list_macros.hpp"

// 使用PLUGINLIB_EXPORT_CLASS宏将硬件类导出为插件
// 这使得控制器管理器可以动态加载此硬件接口
PLUGINLIB_EXPORT_CLASS(
  ros2_control_demo_example_1::RRBotSystemPositionOnlyHardware, hardware_interface::SystemInterface)
