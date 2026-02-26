#include "rclcpp/rclcpp.hpp"

int main(int argc, char * argv[])
{
    // 初始化 ROS 2
    rclcpp::init(argc, argv);
    
    // 创建节点（节点名必须唯一）
    auto node = rclcpp::Node::make_shared("hello_world_node");
    
    // 打印日志
    RCLCPP_INFO(node->get_logger(), "Hello World!");
    
    // 保持节点运行
    rclcpp::spin(node);
    
    // 关闭 ROS 2
    rclcpp::shutdown();
    return 0;
}