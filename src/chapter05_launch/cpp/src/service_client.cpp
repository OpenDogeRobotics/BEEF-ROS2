#include "rclcpp/rclcpp.hpp"
#include "example_interfaces/srv/add_two_ints.hpp"

class ServiceClient : public rclcpp::Node
{
public:
    ServiceClient() : Node("service_client")
    {
        // 声明参数
        this->declare_parameter("service_name", "add_two_ints");
        this->declare_parameter("call_frequency", 1.0);
        this->declare_parameter("a_value", 10);
        this->declare_parameter("b_value", 20);
        
        // 获取参数
        std::string service_name = this->get_parameter("service_name").as_string();
        double frequency = this->get_parameter("call_frequency").as_double();
        a_value_ = this->get_parameter("a_value").as_int();
        b_value_ = this->get_parameter("b_value").as_int();
        
        // 创建服务客户端
        client_ = this->create_client<example_interfaces::srv::AddTwoInts>(service_name);
        
        // 创建定时器
        timer_ = this->create_wall_timer(
            std::chrono::duration<double>(1.0 / frequency),
            std::bind(&ServiceClient::timer_callback, this));
        
        RCLCPP_INFO(this->get_logger(), "服务客户端已启动");
        RCLCPP_INFO(this->get_logger(), "服务名称: /%s", service_name.c_str());
        RCLCPP_INFO(this->get_logger(), "调用频率: %.1f Hz", frequency);
        RCLCPP_INFO(this->get_logger(), "参数值: a=%d, b=%d", a_value_, b_value_);
    }

private:
    void timer_callback()
    {
        if (!client_->wait_for_service(std::chrono::seconds(1))) {
            RCLCPP_WARN(this->get_logger(), "服务不可用，等待中...");
            return;
        }
        
        auto request = std::make_shared<example_interfaces::srv::AddTwoInts::Request>();
        request->a = a_value_;
        request->b = b_value_;
        
        auto future = client_->async_send_request(request);
        
        if (rclcpp::spin_until_future_complete(this->shared_from_this(), future) == 
            rclcpp::FutureReturnCode::SUCCESS) {
            RCLCPP_INFO(this->get_logger(), "服务调用成功: %d + %d = %ld", 
                       a_value_, b_value_, future.get()->sum);
        } else {
            RCLCPP_ERROR(this->get_logger(), "服务调用失败");
        }
    }

    rclcpp::Client<example_interfaces::srv::AddTwoInts>::SharedPtr client_;
    rclcpp::TimerBase::SharedPtr timer_;
    int a_value_;
    int b_value_;
};

int main(int argc, char * argv[])
{
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<ServiceClient>());
    rclcpp::shutdown();
    return 0;
} 