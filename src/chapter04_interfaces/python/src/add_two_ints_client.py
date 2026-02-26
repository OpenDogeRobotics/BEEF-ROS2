#!/usr/bin/env python3
import sys
import rclpy
from rclpy.node import Node
from chapter04_interfaces_cpp.srv import AddTwoInts

class AddTwoIntsClient(Node):
    def __init__(self):
        super().__init__('add_two_ints_client')
        self.client = self.create_client(AddTwoInts, 'add_two_ints')
        while not self.client.wait_for_service(timeout_sec=1.0):
            self.get_logger().info('等待服务端上线...')

    def send_request(self, a, b):
        req = AddTwoInts.Request()
        req.a = a
        req.b = b
        future = self.client.call_async(req)
        rclpy.spin_until_future_complete(self, future)
        if future.result() is not None:
            self.get_logger().info(f'请求: a={a}, b={b}, 响应sum={future.result().sum}')
        else:
            self.get_logger().error('服务调用失败')

def main(args=None):
    rclpy.init(args=args)
    node = AddTwoIntsClient()
    a = int(sys.argv[1]) if len(sys.argv) > 1 else 1
    b = int(sys.argv[2]) if len(sys.argv) > 2 else 2
    node.send_request(a, b)
    node.destroy_node()
    rclpy.shutdown()

if __name__ == '__main__':
    main() 