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
//
// Author: Denis Štogl (Stogl Robotics Consulting)
//

/**
 * @file example_gripper.cpp
 * @brief 夹爪控制示例：通过发布 Float64MultiArray 到 /gripper_controller/commands 控制夹爪开合
 *
 * 行为说明：依次发布 0 -> 0.38 -> 0.19 -> 0 的目标开合值，每步间隔 1 秒，用于演示简单的位置命令发布流程。
 */
#include <memory>  // 智能指针支持
#include <string>  // 字符串类型
#include <vector>  // 动态数组容器

#include "rclcpp/rclcpp.hpp"  // ROS 2 C++ 客户端库

#include "std_msgs/msg/float64_multi_array.hpp"  // 标准浮点数组消息类型

int main(int argc, char * argv[])
{
  // 初始化 ROS 2 客户端
  rclcpp::init(argc, argv);

  // 创建节点：用于发布夹爪控制命令
  std::shared_ptr<rclcpp::Node> node = std::make_shared<rclcpp::Node>("gripper_test_node");

  // 创建发布器：向 /gripper_controller/commands 话题发布 Float64MultiArray 消息，队列深度 10
  auto publisher = node->create_publisher<std_msgs::msg::Float64MultiArray>(
    "/gripper_controller/commands", 10);

  RCLCPP_INFO(node->get_logger(), "node created");

  // 构造待发布的命令数据容器
  std_msgs::msg::Float64MultiArray commands;

  using namespace std::chrono_literals;

  // 第一次发布：关闭到 0
  commands.data.push_back(0);
  publisher->publish(commands);
  std::this_thread::sleep_for(1s);

  // 第二次发布：张开到 0.38（示例值，含义依赖控制器/模型配置）
  commands.data[0] = 0.38;
  publisher->publish(commands);
  std::this_thread::sleep_for(1s);

  // 第三次发布：收拢到 0.19
  commands.data[0] = 0.19;
  publisher->publish(commands);
  std::this_thread::sleep_for(1s);

  // 第四次发布：再次关闭到 0
  commands.data[0] = 0;
  publisher->publish(commands);
  std::this_thread::sleep_for(1s);

  // 关闭 ROS 2
  rclcpp::shutdown();

  return 0;
}
