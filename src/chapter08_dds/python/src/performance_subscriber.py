#!/usr/bin/env python3
import rclpy
from rclpy.node import Node
from std_msgs.msg import String
import time

class PerformanceSubscriber(Node):
    def __init__(self):
        super().__init__('performance_subscriber')
        self.subscription = self.create_subscription(
            String, 'test_topic', self.listener_callback, 10)
        self.message_count = 0
        self.start_time = time.time()
    def listener_callback(self, msg):
        self.message_count += 1
        if self.message_count % 1000 == 0:
            elapsed = time.time() - self.start_time
            rate = self.message_count / elapsed
            self.get_logger().info(f"Received {self.message_count} messages, rate: {rate:.2f} Hz")
def main(args=None):
    rclpy.init(args=args)
    node = PerformanceSubscriber()
    rclpy.spin(node)
    node.destroy_node()
    rclpy.shutdown()
if __name__ == '__main__':
    main()
