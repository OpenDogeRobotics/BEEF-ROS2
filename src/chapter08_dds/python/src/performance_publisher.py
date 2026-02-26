#!/usr/bin/env python3
import rclpy
from rclpy.node import Node
from std_msgs.msg import String
import time

class PerformancePublisher(Node):
    def __init__(self):
        super().__init__('performance_publisher')
        self.publisher = self.create_publisher(String, 'test_topic', 10)
        self.timer = self.create_timer(0.01, self.timer_callback)  # 100Hz
        self.message_count = 0
        self.start_time = time.time()
    def timer_callback(self):
        msg = String()
        msg.data = f"Message {self.message_count} at {time.time()}"
        self.publisher.publish(msg)
        self.message_count += 1
        if self.message_count % 1000 == 0:
            elapsed = time.time() - self.start_time
            rate = self.message_count / elapsed
            self.get_logger().info(f"Published {self.message_count} messages, rate: {rate:.2f} Hz")
def main(args=None):
    rclpy.init(args=args)
    node = PerformancePublisher()
    rclpy.spin(node)
    node.destroy_node()
    rclpy.shutdown()
if __name__ == '__main__':
    main()
