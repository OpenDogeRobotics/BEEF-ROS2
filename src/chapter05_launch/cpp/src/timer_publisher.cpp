#include "rclcpp/rclcpp.hpp"
#include "std_msgs/msg/string.hpp"

class TimerPublisher : public rclcpp::Node
{
public:
    TimerPublisher() : Node("timer_publisher")
    {
        // 声明参数
        this->declare_parameter("publish_frequency", 2.0);
        this->declare_parameter("message_prefix", "Hello from timer");
        
        // 获取参数
        double frequency = this->get_parameter("publish_frequency").as_double();
        std::string prefix = this->get_parameter("message_prefix").as_string();
        
        // 创建发布者
        publisher_ = this->create_publisher<std_msgs::msg::String>("timer_topic", 10);
        
        // 创建定时器
        timer_ = this->create_wall_timer(
            std::chrono::duration<double>(1.0 / frequency),
            std::bind(&TimerPublisher::timer_callback, this));
        
        RCLCPP_INFO(this->get_logger(), "定时器发布者已启动");
        RCLCPP_INFO(this->get_logger(), "发布频率: %.1f Hz", frequency);
        RCLCPP_INFO(this->get_logger(), "发布话题: /timer_topic");
    }

private:
    void timer_callback()
    {
        static int counter = 0;
        counter++;
        
        auto message = std_msgs::msg::String();
        std::string prefix = this->get_parameter("message_prefix").as_string();
        message.data = prefix + " #" + std::to_string(counter);
        
        publisher_->publish(message);
        RCLCPP_INFO(this->get_logger(), "发布: '%s'", message.data.c_str());
    }

    rclcpp::Publisher<std_msgs::msg::String>::SharedPtr publisher_;
    rclcpp::TimerBase::SharedPtr timer_;
};

int main(int argc, char * argv[])
{
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<TimerPublisher>());
    rclcpp::shutdown();
    return 0;
} 