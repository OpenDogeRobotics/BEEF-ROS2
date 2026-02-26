#include "rclcpp/rclcpp.hpp"
#include "custom_interfaces/msg/student.hpp"  // 引入自定义消息

class StudentPublisher : public rclcpp::Node  // 继承Node类
{
public:
  StudentPublisher() : Node("student_publisher")
  {
    publisher_ = this->create_publisher<custom_interfaces::msg::Student>("student_info", 10);
    timer_ = this->create_wall_timer(
      std::chrono::seconds(2),
      std::bind(&StudentPublisher::publish_student, this)
    );
    RCLCPP_INFO(this->get_logger(), "学生信息发布者已启动！");
  }
private:
  void publish_student()
  {
    auto msg = custom_interfaces::msg::Student();
    msg.name = "张三";
    msg.age = 18;
    msg.score = 95.5;
    publisher_->publish(msg);
    RCLCPP_INFO(this->get_logger(), "发布学生信息：姓名=%s, 年龄=%d, 成绩=%.1f", 
                msg.name.c_str(), msg.age, msg.score);
  }
  rclcpp::Publisher<custom_interfaces::msg::Student>::SharedPtr publisher_;
  rclcpp::TimerBase::SharedPtr timer_;
};

int main(int argc, char * argv[])
{
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<StudentPublisher>());
  rclcpp::shutdown();
  return 0;
} 