#!/usr/bin/env python3

import rclpy
from rclpy.node import Node
from std_msgs.msg import String

class TimerPublisher(Node):
    def __init__(self):
        super().__init__('timer_publisher')
        
        # 声明参数
        self.declare_parameter('publish_frequency', 2.0)
        self.declare_parameter('message_prefix', 'Hello from timer')
        
        # 获取参数
        frequency = self.get_parameter('publish_frequency').get_parameter_value().double_value
        self.prefix = self.get_parameter('message_prefix').get_parameter_value().string_value
        
        # 创建发布者
        self.publisher = self.create_publisher(String, 'timer_topic', 10)
        
        # 创建定时器
        self.timer = self.create_timer(1.0 / frequency, self.timer_callback)
        
        # 计数器
        self.counter = 0
        
        self.get_logger().info('定时器发布者已启动')
        self.get_logger().info(f'发布频率: {frequency} Hz')
        self.get_logger().info('发布话题: /timer_topic')
    
    def timer_callback(self):
        """定时器回调函数"""
        self.counter += 1
        
        message = String()
        message.data = f'{self.prefix} #{self.counter}'
        
        self.publisher.publish(message)
        self.get_logger().info(f'发布: "{message.data}"')

def main(args=None):
    rclpy.init(args=args)
    node = TimerPublisher()
    
    try:
        rclpy.spin(node)
    except KeyboardInterrupt:
        pass
    finally:
        node.destroy_node()
        rclpy.shutdown()

if __name__ == '__main__':
    main() 