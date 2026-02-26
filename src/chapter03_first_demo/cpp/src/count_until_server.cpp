#include "rclcpp/rclcpp.hpp"
#include "rclcpp_action/rclcpp_action.hpp"
#include "custom_interfaces/action/count_until.hpp"
#include <chrono>
#include <thread>

using CountUntil = custom_interfaces::action::CountUntil;
using GoalHandleCountUntil = rclcpp_action::ServerGoalHandle<CountUntil>;

class CountUntilServer : public rclcpp::Node
{
public:
  CountUntilServer() : Node("count_until_server")
  {
    action_server_ = rclcpp_action::create_server<CountUntil>(
      this,
      "count_until",
      std::bind(&CountUntilServer::handle_goal, this, std::placeholders::_1, std::placeholders::_2),
      std::bind(&CountUntilServer::handle_cancel, this, std::placeholders::_1),
      std::bind(&CountUntilServer::handle_accepted, this, std::placeholders::_1)
    );
    RCLCPP_INFO(this->get_logger(), "计数动作服务器已启动！");
  }
private:
  rclcpp_action::GoalResponse handle_goal(const rclcpp_action::GoalUUID & uuid, std::shared_ptr<const CountUntil::Goal> goal)
  {
    RCLCPP_INFO(this->get_logger(), "收到计数目标：从1数到%d，间隔%d秒", goal->target, goal->period);
    if (goal->target <= 0 || goal->period <= 0) {
      return rclcpp_action::GoalResponse::REJECT;
    }
    return rclcpp_action::GoalResponse::ACCEPT_AND_EXECUTE;
  }
  rclcpp_action::CancelResponse handle_cancel(const std::shared_ptr<GoalHandleCountUntil> goal_handle)
  {
    RCLCPP_INFO(this->get_logger(), "收到取消请求！");
    return rclcpp_action::CancelResponse::ACCEPT;
  }
  void handle_accepted(const std::shared_ptr<GoalHandleCountUntil> goal_handle)
  {
    std::thread{std::bind(&CountUntilServer::execute, this, std::placeholders::_1), goal_handle}.detach();
  }
  void execute(const std::shared_ptr<GoalHandleCountUntil> goal_handle)
  {
    auto start_time = this->now();
    auto goal = goal_handle->get_goal();
    auto feedback = std::make_shared<CountUntil::Feedback>();
    auto result = std::make_shared<CountUntil::Result>();
    int count = 0;
    while (count < goal->target && rclcpp::ok()) {
      if (goal_handle->is_canceling()) {
        result->count = count;
        goal_handle->canceled(result);
        RCLCPP_INFO(this->get_logger(), "任务已取消，当前计数：%d", count);
        return;
      }
      count++;
      feedback->current = count;
      feedback->progress = (float)count / goal->target;
      goal_handle->publish_feedback(feedback);
      RCLCPP_INFO(this->get_logger(), "当前计数：%d，进度：%.2f", count, feedback->progress);
      std::this_thread::sleep_for(std::chrono::seconds(goal->period));
    }
    if (rclcpp::ok()) {
      result->count = count;
      result->duration = (this->now() - start_time).seconds();
      goal_handle->succeed(result);
      RCLCPP_INFO(this->get_logger(), "任务完成！总计数：%d，耗时：%.2f秒", result->count, result->duration);
    }
  }
  rclcpp_action::Server<CountUntil>::SharedPtr action_server_;
};

int main(int argc, char * argv[])
{
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<CountUntilServer>());
  rclcpp::shutdown();
  return 0;
} 