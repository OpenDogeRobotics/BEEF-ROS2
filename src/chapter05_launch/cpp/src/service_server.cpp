#include "rclcpp/rclcpp.hpp"
#include "example_interfaces/srv/add_two_ints.hpp"

using std::placeholders::_1;
using std::placeholders::_2;

class ServiceServer : public rclcpp::Node
{
public:
    ServiceServer() : Node("service_server")
    {
        // 声明参数
        this->declare_parameter("service_name", "add_two_ints");
        this->declare_parameter("enable_logging", true);
        
        // 获取参数
        std::string service_name = this->get_parameter("service_name").as_string();
        bool enable_logging = this->get_parameter("enable_logging").as_bool();
        
        // 创建服务
        service_ = this->create_service<example_interfaces::srv::AddTwoInts>(
            service_name, std::bind(&ServiceServer::add_callback, this, _1, _2));
        
        RCLCPP_INFO(this->get_logger(), "服务服务器已启动");
        RCLCPP_INFO(this->get_logger(), "服务名称: /%s", service_name.c_str());
        RCLCPP_INFO(this->get_logger(), "日志记录: %s", enable_logging ? "启用" : "禁用");
    }

private:
    void add_callback(
        const std::shared_ptr<example_interfaces::srv::AddTwoInts::Request> request,
        std::shared_ptr<example_interfaces::srv::AddTwoInts::Response> response)
    {
        response->sum = request->a + request->b;
        
        bool enable_logging = this->get_parameter("enable_logging").as_bool();
        if (enable_logging) {
            RCLCPP_INFO(this->get_logger(), "收到服务请求: %ld + %ld = %ld", 
                       request->a, request->b, response->sum);
        }
    }

    rclcpp::Service<example_interfaces::srv::AddTwoInts>::SharedPtr service_;
};

int main(int argc, char * argv[])
{
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<ServiceServer>());
    rclcpp::shutdown();
    return 0;
} 