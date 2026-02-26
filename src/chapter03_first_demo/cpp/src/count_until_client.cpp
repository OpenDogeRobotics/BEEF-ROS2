#include "rclcpp/rclcpp.hpp"
#include "rclcpp_action/rclcpp_action.hpp"
#include "custom_interfaces/action/count_until.hpp"
#include <chrono>
#include <memory>

using CountUntil = custom_interfaces::action::CountUntil;
using namespace std::chrono_literals;

class CountUntilClient : public rclcpp::Node
{
public:
  CountUntilClient() : Node("count_until_client")
  {
    client_ = rclcpp_action::create_client<CountUntil>(this, "count_until");
  }
  void send_goal(int target, int period)
  {
    if (!client_->wait_for_action_server(10s)) {
      RCLCPP_ERROR(this->get_logger(), "动作服务器未上线！");
      return;
    }
    auto goal_msg = CountUntil::Goal();
    goal_msg.target = target;
    goal_msg.period = period;
    auto send_goal_options = rclcpp_action::Client<CountUntil>::SendGoalOptions();
    send_goal_options.feedback_callback =
      std::bind(&CountUntilClient::feedback_callback, this, std::placeholders::_1, std::placeholders::_2);
    send_goal_options.result_callback =
      std::bind(&CountUntilClient::result_callback, this, std::placeholders::_1);
    client_->async_send_goal(goal_msg, send_goal_options);
  }
private:
  void feedback_callback(
    rclcpp_action::ClientGoalHandle<CountUntil>::SharedPtr,
    const std::shared_ptr<const CountUntil::Feedback> feedback)
  {
    RCLCPP_INFO(this->get_logger(), "收到反馈：当前计数=%d，进度=%.2f", feedback->current, feedback->progress);
  }
  void result_callback(const rclcpp_action::ClientGoalHandle<CountUntil>::WrappedResult & result)
  {
    switch (result.code) {
      case rclcpp_action::ResultCode::SUCCEEDED:
        RCLCPP_INFO(this->get_logger(), "任务成功！总计数：%d，耗时：%.2f秒", result.result->count, result.result->duration);
        break;
      case rclcpp_action::ResultCode::ABORTED:
        RCLCPP_ERROR(this->get_logger(), "任务被中止！");
        return;
      case rclcpp_action::ResultCode::CANCELED:
        RCLCPP_INFO(this->get_logger(), "任务已取消！");
        return;
      default:
        RCLCPP_ERROR(this->get_logger(), "未知结果状态！");
        return;
    }
  }
  rclcpp_action::Client<CountUntil>::SharedPtr client_;
};

int main(int argc, char * argv[])
{
  rclcpp::init(argc, argv);
  auto client_node = std::make_shared<CountUntilClient>();
  client_node->send_goal(5, 1);
  rclcpp::spin(client_node);
  rclcpp::shutdown();
  return 0;
} 