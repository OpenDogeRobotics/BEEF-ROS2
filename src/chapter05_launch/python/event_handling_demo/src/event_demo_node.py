#!/usr/bin/env python3

import rclpy
from rclpy.node import Node
from std_msgs.msg import String
from example_interfaces.srv import AddTwoInts
from geometry_msgs.msg import Twist
import time
import rcl_interfaces.msg

class EventDemoNode(Node):
    def __init__(self):
        super().__init__('event_demo_node')
        
        # 声明参数
        self.declare_parameter('enable_timer', True)
        self.declare_parameter('timer_period', 1.0)
        self.declare_parameter('enable_service', True)
        
        # 获取参数
        self.enable_timer = self.get_parameter('enable_timer').get_parameter_value().bool_value
        self.timer_period = self.get_parameter('timer_period').get_parameter_value().double_value
        self.enable_service = self.get_parameter('enable_service').get_parameter_value().bool_value
        
        # 订阅话题
        self.subscription = self.create_subscription(
            String, 'chatter', self.topic_callback, 10)
        
        # 创建发布者
        self.publisher = self.create_publisher(String, 'chatter', 10)
        self.cmd_vel_pub = self.create_publisher(Twist, 'cmd_vel', 10)
        
        # 条件启动：根据参数决定是否创建服务
        if self.enable_service:
            self.service = self.create_service(
                AddTwoInts, 'add_two_ints', self.add_callback)
            self.get_logger().info('服务已启用')
        
        # 条件启动：根据参数决定是否创建定时器
        if self.enable_timer:
            self.timer = self.create_timer(self.timer_period, self.timer_callback)
            self.get_logger().info(f'定时器已启用，周期: {self.timer_period}秒')
        
        # 计数器
        self.counter = 0
        
        # 参数回调
        self.param_callback = self.add_on_set_parameters_callback(self.parameters_callback)
        
        self.get_logger().info('事件处理节点已启动')
        self.get_logger().info('订阅话题: /chatter')
        self.get_logger().info('发布话题: /chatter, /cmd_vel')
        if self.enable_service:
            self.get_logger().info('服务: /add_two_ints')
    
    def topic_callback(self, msg):
        """消息回调函数"""
        self.get_logger().info(f'收到消息: "{msg.data}"')
        
        # 简单的消息处理逻辑
        if '前进' in msg.data:
            self.publish_cmd_vel(0.5, 0.0)
        elif '停止' in msg.data:
            self.publish_cmd_vel(0.0, 0.0)
    
    def add_callback(self, request, response):
        """服务回调函数"""
        response.sum = request.a + request.b
        self.get_logger().info(f'服务请求: {request.a} + {request.b} = {response.sum}')
        return response
    
    def timer_callback(self):
        """定时器回调函数"""
        self.counter += 1
        
        message = String()
        message.data = f'定时发布消息 #{self.counter}'
        self.publisher.publish(message)
        
        self.get_logger().info(f'定时器发布: "{message.data}"')
        
        # 每10次输出一次特殊信息
        if self.counter % 10 == 0:
            self.get_logger().info('守护条件已触发（模拟）')
    
    def parameters_callback(self, params):
        """参数回调函数"""
        for param in params:
            if param.name == 'timer_period':
                self.get_logger().info(f'定时器周期已更新为: {param.value}秒')
            elif param.name == 'enable_timer':
                self.get_logger().info(f'定时器状态已更新为: {"启用" if param.value else "禁用"}')
        return rcl_interfaces.msg.SetParametersResult(successful=True)
    
    def publish_cmd_vel(self, linear_x, angular_z):
        """发布速度命令"""
        twist = Twist()
        twist.linear.x = linear_x
        twist.angular.z = angular_z
        self.cmd_vel_pub.publish(twist)
        self.get_logger().info(f'发布速度命令: linear.x={linear_x:.2f}, angular.z={angular_z:.2f}')

def main(args=None):
    rclpy.init(args=args)
    node = EventDemoNode()
    
    try:
        rclpy.spin(node)
    except KeyboardInterrupt:
        pass
    finally:
        node.destroy_node()
        rclpy.shutdown()

if __name__ == '__main__':
    main() 