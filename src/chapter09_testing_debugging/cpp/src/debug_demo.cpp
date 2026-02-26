#include "rclcpp/rclcpp.hpp"

class DebugDemoNode : public rclcpp::Node {
public:
  DebugDemoNode() : Node("debug_demo_node") {
    timer_ = this->create_wall_timer(
      std::chrono::seconds(1),
      [this]() {
        RCLCPP_INFO(this->get_logger(), "定时日志：节点正在运行");
      }
    );
  }
private:
  rclcpp::TimerBase::SharedPtr timer_;
};

int main(int argc, char * argv[])
{
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<DebugDemoNode>());
  rclcpp::shutdown();
  return 0;
} 