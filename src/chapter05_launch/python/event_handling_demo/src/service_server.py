#!/usr/bin/env python3

import rclpy
from rclpy.node import Node
from example_interfaces.srv import AddTwoInts

class ServiceServer(Node):
    def __init__(self):
        super().__init__('service_server')
        
        # 声明参数
        self.declare_parameter('service_name', 'add_two_ints')
        self.declare_parameter('enable_logging', True)
        
        # 获取参数
        service_name = self.get_parameter('service_name').get_parameter_value().string_value
        self.enable_logging = self.get_parameter('enable_logging').get_parameter_value().bool_value
        
        # 创建服务
        self.service = self.create_service(
            AddTwoInts, service_name, self.add_callback)
        
        self.get_logger().info('服务服务器已启动')
        self.get_logger().info(f'服务名称: /{service_name}')
        self.get_logger().info(f'日志记录: {"启用" if self.enable_logging else "禁用"}')
    
    def add_callback(self, request, response):
        """服务回调函数"""
        response.sum = request.a + request.b
        
        if self.enable_logging:
            self.get_logger().info(f'收到服务请求: {request.a} + {request.b} = {response.sum}')
        
        return response

def main(args=None):
    rclpy.init(args=args)
    node = ServiceServer()
    
    try:
        rclpy.spin(node)
    except KeyboardInterrupt:
        pass
    finally:
        node.destroy_node()
        rclpy.shutdown()

if __name__ == '__main__':
    main() 