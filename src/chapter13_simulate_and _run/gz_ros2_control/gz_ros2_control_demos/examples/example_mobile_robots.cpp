// Copyright 2022 Open Source Robotics Foundation, Inc.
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

/**
 * @file example_mobile_robots.cpp
 * @brief 移动机器人速度指令示例：周期性发布 TwistStamped 到 /cmd_vel
 *
 * 行为说明：以 20 Hz（每 50 ms）发布线速度 0.1 m/s、角速度 0.1 rad/s 的速度指令，
 * 可用于驱动差分/阿克曼等移动底盘控制器。
 */
#include <memory>

#include <rclcpp/rclcpp.hpp>  // ROS 2 C++ 客户端库

#include <geometry_msgs/msg/twist_stamped.hpp>  // 速度指令消息（带时间戳）

using namespace std::chrono_literals;

int main(int argc, char * argv[])
{
  // 初始化 ROS 2
  rclcpp::init(argc, argv);

  // 创建节点：用于发布底盘速度
  std::shared_ptr<rclcpp::Node> node =
    std::make_shared<rclcpp::Node>("example_mobile_robots_node");

  // 创建发布器：向 /cmd_vel 发布 TwistStamped 指令，队列深度 10
  auto publisher = node->create_publisher<geometry_msgs::msg::TwistStamped>(
    "/cmd_vel", 10);

  RCLCPP_INFO(node->get_logger(), "node created");

  // 构造速度命令（线速度 x=0.1 m/s，角速度 z=0.1 rad/s）
  geometry_msgs::msg::TwistStamped command;

  command.twist.linear.x = 0.1;
  command.twist.linear.y = 0.0;
  command.twist.linear.z = 0.0;

  command.twist.angular.x = 0.0;
  command.twist.angular.y = 0.0;
  command.twist.angular.z = 0.1;

  // 以固定频率循环发布，并更新时间戳
  while (1) {
    command.header.stamp = node->now();  // 更新时间戳
    publisher->publish(command);         // 发布指令
    std::this_thread::sleep_for(50ms);   // 20Hz
    rclcpp::spin_some(node);             // 处理回调（若有）
  }
  // 结束并关闭 ROS 2
  rclcpp::shutdown();

  return 0;
}
