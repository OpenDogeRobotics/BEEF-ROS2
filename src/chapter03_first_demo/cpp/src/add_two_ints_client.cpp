#include "rclcpp/rclcpp.hpp"
#include "custom_interfaces/srv/add_two_ints.hpp"
#include <chrono>
#include <cstdlib>
#include <memory>

using namespace std::chrono_literals;

int main(int argc, char * argv[])
{
  rclcpp::init(argc, argv);
  if (argc != 3) {
    RCLCPP_INFO(rclcpp::get_logger("rclcpp"), "用法: ros2 run cpp_interface_demo add_client 整数1 整数2");
    return 1;
  }
  std::shared_ptr<rclcpp::Node> node = rclcpp::Node::make_shared("add_two_ints_client");
  rclcpp::Client<custom_interfaces::srv::AddTwoInts>::SharedPtr client =
    node->create_client<custom_interfaces::srv::AddTwoInts>("add_two_ints");
  auto request = std::make_shared<custom_interfaces::srv::AddTwoInts::Request>();
  request->a = atoll(argv[1]);
  request->b = atoll(argv[2]);
  while (!client->wait_for_service(1s)) {
    if (!rclcpp::ok()) {
      RCLCPP_ERROR(rclcpp::get_logger("rclcpp"), "客户端被中断，未收到服务响应");
      return 0;
    }
    RCLCPP_INFO(rclcpp::get_logger("rclcpp"), "服务未就绪，等待中...");
  }
  auto result = client->async_send_request(request);
  if (rclcpp::spin_until_future_complete(node, result) == rclcpp::FutureReturnCode::SUCCESS) {
    RCLCPP_INFO(rclcpp::get_logger("rclcpp"), "两数之和: %ld", result.get()->sum);
  } else {
    RCLCPP_ERROR(rclcpp::get_logger("rclcpp"), "服务调用失败");
  }
  rclcpp::shutdown();
  return 0;
} 