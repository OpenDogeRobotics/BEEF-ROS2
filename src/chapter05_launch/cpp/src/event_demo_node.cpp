#include "rclcpp/rclcpp.hpp"
#include "std_msgs/msg/string.hpp"
#include "example_interfaces/srv/add_two_ints.hpp"
#include "geometry_msgs/msg/twist.hpp"

using std::placeholders::_1;
using std::placeholders::_2;

class EventDemoNode : public rclcpp::Node
{
public:
    EventDemoNode() : Node("event_demo_node")
    {
        // 声明参数
        this->declare_parameter("enable_timer", true);
        this->declare_parameter("timer_period", 1.0);
        this->declare_parameter("enable_service", true);
        
        // 获取参数
        bool enable_timer = this->get_parameter("enable_timer").as_bool();
        double timer_period = this->get_parameter("timer_period").as_double();
        bool enable_service = this->get_parameter("enable_service").as_bool();

        // 订阅话题
        subscription_ = this->create_subscription<std_msgs::msg::String>(
            "chatter", 10, std::bind(&EventDemoNode::topic_callback, this, _1));

        // 创建发布者
        publisher_ = this->create_publisher<std_msgs::msg::String>("chatter", 10);
        
        // 创建速度发布者
        cmd_vel_pub_ = this->create_publisher<geometry_msgs::msg::Twist>("cmd_vel", 10);

        // 条件启动：根据参数决定是否创建服务
        if (enable_service) {
            service_ = this->create_service<example_interfaces::srv::AddTwoInts>(
                "add_two_ints", std::bind(&EventDemoNode::add_callback, this, _1, _2));
            RCLCPP_INFO(this->get_logger(), "服务已启用");
        }

        // 条件启动：根据参数决定是否创建定时器
        if (enable_timer) {
            timer_ = this->create_wall_timer(
                std::chrono::duration<double>(timer_period),
                std::bind(&EventDemoNode::timer_callback, this));
            RCLCPP_INFO(this->get_logger(), "定时器已启用，周期: %.1f秒", timer_period);
        }

        // 创建守护条件
        guard_condition_ = std::make_shared<rclcpp::GuardCondition>();
        
        // 创建参数回调
        param_callback_handle_ = this->add_on_set_parameters_callback(
            std::bind(&EventDemoNode::parameters_callback, this, std::placeholders::_1));

        RCLCPP_INFO(this->get_logger(), "事件处理节点已启动");
        RCLCPP_INFO(this->get_logger(), "订阅话题: /chatter");
        RCLCPP_INFO(this->get_logger(), "发布话题: /chatter, /cmd_vel");
        if (enable_service) {
            RCLCPP_INFO(this->get_logger(), "服务: /add_two_ints");
        }
    }

private:
    // 消息回调
    void topic_callback(const std_msgs::msg::String::SharedPtr msg)
    {
        RCLCPP_INFO(this->get_logger(), "收到消息: '%s'", msg->data.c_str());
        
        // 简单的消息处理逻辑
        if (msg->data.find("前进") != std::string::npos) {
            publish_cmd_vel(0.5, 0.0);
        } else if (msg->data.find("停止") != std::string::npos) {
            publish_cmd_vel(0.0, 0.0);
        }
    }

    // 服务回调
    void add_callback(
        const std::shared_ptr<example_interfaces::srv::AddTwoInts::Request> request,
        std::shared_ptr<example_interfaces::srv::AddTwoInts::Response> response)
    {
        response->sum = request->a + request->b;
        RCLCPP_INFO(this->get_logger(), "服务请求: %ld + %ld = %ld", 
                   request->a, request->b, response->sum);
    }

    // 定时器回调
    void timer_callback()
    {
        static int counter = 0;
        counter++;
        
        auto message = std_msgs::msg::String();
        message.data = "定时发布消息 #" + std::to_string(counter);
        publisher_->publish(message);
        
        RCLCPP_INFO(this->get_logger(), "定时器发布: '%s'", message.data.c_str());
        
        // 每10次触发一次守护条件
        if (counter % 10 == 0) {
            guard_condition_->trigger();
            RCLCPP_INFO(this->get_logger(), "守护条件已触发");
        }
    }

    // 参数回调
    rcl_interfaces::msg::SetParametersResult parameters_callback(
        const std::vector<rclcpp::Parameter> & parameters)
    {
        rcl_interfaces::msg::SetParametersResult result;
        result.successful = true;

        for (const auto & param : parameters) {
            if (param.get_name() == "timer_period") {
                RCLCPP_INFO(this->get_logger(), "定时器周期已更新为: %.1f秒", param.as_double());
            } else if (param.get_name() == "enable_timer") {
                RCLCPP_INFO(this->get_logger(), "定时器状态已更新为: %s", 
                           param.as_bool() ? "启用" : "禁用");
            }
        }

        return result;
    }

    // 发布速度命令
    void publish_cmd_vel(double linear_x, double angular_z)
    {
        auto twist = geometry_msgs::msg::Twist();
        twist.linear.x = linear_x;
        twist.angular.z = angular_z;
        cmd_vel_pub_->publish(twist);
        RCLCPP_INFO(this->get_logger(), "发布速度命令: linear.x=%.2f, angular.z=%.2f", 
                   linear_x, angular_z);
    }

    rclcpp::Subscription<std_msgs::msg::String>::SharedPtr subscription_;
    rclcpp::Publisher<std_msgs::msg::String>::SharedPtr publisher_;
    rclcpp::Publisher<geometry_msgs::msg::Twist>::SharedPtr cmd_vel_pub_;
    rclcpp::Service<example_interfaces::srv::AddTwoInts>::SharedPtr service_;
    rclcpp::TimerBase::SharedPtr timer_;
    rclcpp::GuardCondition::SharedPtr guard_condition_;
    OnSetParametersCallbackHandle::SharedPtr param_callback_handle_;
};

int main(int argc, char * argv[])
{
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<EventDemoNode>());
    rclcpp::shutdown();
    return 0;
} 