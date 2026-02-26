#!/usr/bin/env python3

import rclpy
from rclpy.node import Node
from example_interfaces.srv import AddTwoInts

class ServiceClient(Node):
    def __init__(self):
        super().__init__('service_client')
        
        # 声明参数
        self.declare_parameter('service_name', 'add_two_ints')
        self.declare_parameter('call_frequency', 1.0)
        self.declare_parameter('a_value', 10)
        self.declare_parameter('b_value', 20)
        
        # 获取参数
        service_name = self.get_parameter('service_name').get_parameter_value().string_value
        frequency = self.get_parameter('call_frequency').get_parameter_value().double_value
        self.a_value = self.get_parameter('a_value').get_parameter_value().integer_value
        self.b_value = self.get_parameter('b_value').get_parameter_value().integer_value
        
        # 创建服务客户端
        self.client = self.create_client(AddTwoInts, service_name)
        
        # 创建定时器
        self.timer = self.create_timer(1.0 / frequency, self.timer_callback)
        
        self.get_logger().info('服务客户端已启动')
        self.get_logger().info(f'服务名称: /{service_name}')
        self.get_logger().info(f'调用频率: {frequency} Hz')
        self.get_logger().info(f'参数值: a={self.a_value}, b={self.b_value}')
    
    def timer_callback(self):
        """定时器回调函数"""
        if not self.client.wait_for_service(timeout_sec=1.0):
            self.get_logger().warn('服务不可用，等待中...')
            return
        
        request = AddTwoInts.Request()
        request.a = self.a_value
        request.b = self.b_value
        
        future = self.client.call_async(request)
        future.add_done_callback(self.service_callback)
    
    def service_callback(self, future):
        """服务回调函数"""
        try:
            result = future.result()
            self.get_logger().info(f'服务调用成功: {self.a_value} + {self.b_value} = {result.sum}')
        except Exception as e:
            self.get_logger().error(f'服务调用失败: {e}')

def main(args=None):
    rclpy.init(args=args)
    node = ServiceClient()
    
    try:
        rclpy.spin(node)
    except KeyboardInterrupt:
        pass
    finally:
        node.destroy_node()
        rclpy.shutdown()

if __name__ == '__main__':
    main() 