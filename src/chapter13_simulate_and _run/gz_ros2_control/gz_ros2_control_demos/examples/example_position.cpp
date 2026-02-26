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

/**
 * @file example_position.cpp
 * @brief 关节轨迹控制示例程序
 * 
 * 这个示例程序演示了如何使用ROS2的action客户端来控制机器人关节的位置。
 * 程序会发送一系列轨迹点，让slider_to_cart关节按照指定的时间序列移动到不同位置。
 */

#include <chrono>          // 时间相关功能
#include <memory>          // 智能指针
#include <string>          // 字符串处理
#include <vector>          // 动态数组

#include <rclcpp/rclcpp.hpp>                              // ROS2 C++客户端库
#include <rclcpp_action/rclcpp_action.hpp>                // ROS2 Action客户端库

#include <control_msgs/action/follow_joint_trajectory.hpp> // 关节轨迹跟踪Action消息

// 全局变量定义
std::shared_ptr<rclcpp::Node> node;                      // ROS2节点指针
bool common_goal_accepted = false;                       // 目标是否被接受的标志
rclcpp_action::ResultCode common_resultcode = rclcpp_action::ResultCode::UNKNOWN;  // Action执行结果代码
int common_action_result_code = control_msgs::action::FollowJointTrajectory_Result::SUCCESSFUL;  // 轨迹跟踪结果代码

std::vector<double> desired_goals = {0, -1, 1, 0.0};     // 期望的目标位置序列
unsigned int ct_goals_reached = 0;                       // 已达到的目标数量计数器

/**
 * @brief 目标响应回调函数
 * 
 * 当Action服务器响应客户端发送的目标时调用此函数。
 * 用于检查目标是否被服务器接受。
 * 
 * @param future 包含目标句柄的future对象
 */
void common_goal_response(
  rclcpp_action::ClientGoalHandle
  <control_msgs::action::FollowJointTrajectory>::SharedPtr future)
{
  RCLCPP_DEBUG(
    node->get_logger(), "common_goal_response time: %f",
    rclcpp::Clock().now().seconds());
  auto goal_handle = future.get();
  if (!goal_handle) {
    common_goal_accepted = false;
    printf("Goal rejected\n");  // 目标被拒绝
  } else {
    common_goal_accepted = true;
    printf("Goal accepted\n");  // 目标被接受
  }
}

/**
 * @brief 结果响应回调函数
 * 
 * 当Action执行完成时调用此函数，用于处理执行结果。
 * 根据不同的结果代码进行相应的处理。
 * 
 * @param result 包含Action执行结果的对象
 */
void common_result_response(
  const rclcpp_action::ClientGoalHandle
  <control_msgs::action::FollowJointTrajectory>::WrappedResult & result)
{
  printf("common_result_response time: %f\n", rclcpp::Clock(RCL_ROS_TIME).now().seconds());
  common_resultcode = result.code;                    // 保存结果代码
  common_action_result_code = result.result->error_code;  // 保存错误代码
  switch (result.code) {
    case rclcpp_action::ResultCode::SUCCEEDED:
      printf("Action goal succeeded\n");            // Action执行成功
      break;
    case rclcpp_action::ResultCode::ABORTED:
      printf("Action goal was aborted\n");          // Action被中止
      return;
    case rclcpp_action::ResultCode::CANCELED:
      printf("Action goal was canceled\n");         // Action被取消
      return;
    default:
      printf("Action goal: Unknown result code\n");  // 未知结果代码
      return;
  }
}

/**
 * @brief 反馈回调函数
 * 
 * 在Action执行过程中定期调用此函数，用于接收和处理执行反馈信息。
 * 显示期望位置、实际位置，并检查是否达到目标位置。
 * 
 * @param goal_handle 目标句柄（未使用）
 * @param feedback 包含反馈信息的对象
 */
void common_feedback(
  rclcpp_action::ClientGoalHandle<control_msgs::action::FollowJointTrajectory>::SharedPtr,
  const std::shared_ptr<const control_msgs::action::FollowJointTrajectory::Feedback> feedback)
{
  // 显示期望的位置和速度
  std::cout << "feedback->desired: positions: " << feedback->desired.positions.at(0);
  std::cout << ", velocities: " << feedback->desired.velocities.at(0) << std::endl;

  // 显示实际位置
  std::cout << "feedback->actual: positions: " << feedback->actual.positions.at(0);
  std::cout << std::endl;

  // 检查是否达到当前目标位置
  if (ct_goals_reached < desired_goals.size()) {
    if (fabs(feedback->actual.positions[0] - desired_goals.at(ct_goals_reached)) < 0.1) {
      std::cout << "Goal # " << ct_goals_reached << ": " << desired_goals.at(ct_goals_reached) <<
        " reached" << std::endl;  // 目标已达到
      ct_goals_reached++;  // 增加已达到目标的计数
      if (ct_goals_reached < desired_goals.size()) {
        std::cout << "next goal # " << ct_goals_reached << ": " <<
          desired_goals.at(ct_goals_reached) <<
          std::endl;  // 显示下一个目标
      }
    }
  }
}

/**
 * @brief 主函数
 * 
 * 程序入口点，创建ROS2节点和Action客户端，发送轨迹目标并等待执行完成。
 */
int main(int argc, char * argv[])
{
  // 初始化ROS2
  rclcpp::init(argc, argv);
  // 创建节点
  node = std::make_shared<rclcpp::Node>("trajectory_test_node");

  RCLCPP_DEBUG(node->get_logger(), "node created");

  // 创建Action客户端
  rclcpp_action::Client<control_msgs::action::FollowJointTrajectory>::SharedPtr action_client;
  action_client = rclcpp_action::create_client<control_msgs::action::FollowJointTrajectory>(
    node->get_node_base_interface(),
    node->get_node_graph_interface(),
    node->get_node_logging_interface(),
    node->get_node_waitables_interface(),
    "/joint_trajectory_controller/follow_joint_trajectory");  // Action服务器话题名

  while (true) {
    bool response =
      action_client->wait_for_action_server(std::chrono::seconds(1));
    if (!response) {
      using namespace std::chrono_literals;
      std::this_thread::sleep_for(2000ms);
      RCLCPP_WARN(node->get_logger(), "Trying to connect to the server again");
      continue;
    } else {
      break;
    }
  }

  RCLCPP_DEBUG(node->get_logger(), "Created action server");

  // 需要控制的关节名称（与控制器配置一致）
  std::vector<std::string> joint_names = {"slider_to_cart"};

  // 准备多个轨迹点，每个点包含时间与目标位置
  std::vector<trajectory_msgs::msg::JointTrajectoryPoint> points;
  trajectory_msgs::msg::JointTrajectoryPoint point;
  point.time_from_start = rclcpp::Duration::from_seconds(1.0);
  point.positions.resize(joint_names.size());
  point.positions[0] = desired_goals[0];

  trajectory_msgs::msg::JointTrajectoryPoint point2;
  point2.time_from_start = rclcpp::Duration::from_seconds(2.0);
  point2.positions.resize(joint_names.size());
  point2.positions[0] = desired_goals[1];

  trajectory_msgs::msg::JointTrajectoryPoint point3;
  point3.time_from_start = rclcpp::Duration::from_seconds(3.0);
  point3.positions.resize(joint_names.size());
  point3.positions[0] = desired_goals[2];

  trajectory_msgs::msg::JointTrajectoryPoint point4;
  point4.time_from_start = rclcpp::Duration::from_seconds(4.0);
  point4.positions.resize(joint_names.size());
  point4.positions[0] = desired_goals[3];

  // 将轨迹点压入序列
  points.push_back(point);
  points.push_back(point2);
  points.push_back(point3);
  points.push_back(point4);

  // 发送目标相关选项与回调
  rclcpp_action::Client<control_msgs::action::FollowJointTrajectory>::SendGoalOptions opt;
  opt.goal_response_callback = std::bind(common_goal_response, std::placeholders::_1);
  opt.result_callback = std::bind(common_result_response, std::placeholders::_1);
  opt.feedback_callback = std::bind(common_feedback, std::placeholders::_1, std::placeholders::_2);

  // 构造并发送轨迹目标
  control_msgs::action::FollowJointTrajectory_Goal goal_msg;
  goal_msg.goal_time_tolerance = rclcpp::Duration::from_seconds(1.0);
  goal_msg.trajectory.joint_names = joint_names;
  goal_msg.trajectory.points = points;

  RCLCPP_DEBUG(node->get_logger(), "async_send_goal");
  auto goal_handle_future = action_client->async_send_goal(goal_msg, opt);

  // 等待服务器接受目标
  if (rclcpp::spin_until_future_complete(node, goal_handle_future) !=
    rclcpp::FutureReturnCode::SUCCESS)
  {
    RCLCPP_ERROR(node->get_logger(), "send goal call failed :(");
    action_client.reset();
    node.reset();
    return 1;
  }
  RCLCPP_INFO(node->get_logger(), "send goal call ok :)");

  rclcpp_action::ClientGoalHandle<control_msgs::action::FollowJointTrajectory>::SharedPtr
    goal_handle = goal_handle_future.get();
  if (!goal_handle) {
    RCLCPP_ERROR(node->get_logger(), "Goal was rejected by server");
    action_client.reset();
    node.reset();
    return 1;
  }
  RCLCPP_INFO(node->get_logger(), "Goal was accepted by server");

  // 等待执行完成并获取结果
  auto result_future = action_client->async_get_result(goal_handle);
  RCLCPP_INFO(node->get_logger(), "Waiting for result");
  if (rclcpp::spin_until_future_complete(node, result_future) !=
    rclcpp::FutureReturnCode::SUCCESS)
  {
    RCLCPP_ERROR(node->get_logger(), "get result call failed :(");
    action_client.reset();
    node.reset();
    return 1;
  }
  action_client.reset();

  // 简单校验：是否所有目标都到达
  if (desired_goals.size() != ct_goals_reached) {
    RCLCPP_ERROR(node->get_logger(), "Not all the goals were reached");
    rclcpp::shutdown();
    return -1;
  }

  node.reset();

  rclcpp::shutdown();

  return 0;
}
