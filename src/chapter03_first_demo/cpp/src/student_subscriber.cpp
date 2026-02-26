#include "rclcpp/rclcpp.hpp"
#include "custom_interfaces/msg/student.hpp"

class StudentSubscriber : public rclcpp::Node
{
public:
  StudentSubscriber() : Node("student_subscriber")
  {
    subscriber_ = this->create_subscription<custom_interfaces::msg::Student>(
      "student_info",
      10,
      std::bind(&StudentSubscriber::student_callback, this, std::placeholders::_1)
    );
    RCLCPP_INFO(this->get_logger(), "学生信息订阅者已启动！");
  }
private:
  void student_callback(const custom_interfaces::msg::Student & msg) const
  {
    RCLCPP_INFO(this->get_logger(), "收到学生信息：姓名=%s, 年龄=%d, 成绩=%.1f", 
                msg.name.c_str(), msg.age, msg.score);
  }
  rclcpp::Subscription<custom_interfaces::msg::Student>::SharedPtr subscriber_;
};

int main(int argc, char * argv[])
{
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<StudentSubscriber>());
  rclcpp::shutdown();
  return 0;
} 