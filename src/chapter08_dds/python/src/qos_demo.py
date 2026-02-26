#!/usr/bin/env python3
import rclpy
from rclpy.node import Node
from std_msgs.msg import String
from rclpy.qos import QoSProfile, ReliabilityPolicy, DurabilityPolicy, HistoryPolicy
from rclpy.executors import MultiThreadedExecutor

class QoSDemoPublisher(Node):
    def __init__(self):
        super().__init__('qos_demo_publisher')
        qos = QoSProfile(
            reliability=ReliabilityPolicy.RELIABLE,
            durability=DurabilityPolicy.VOLATILE,
            history=HistoryPolicy.KEEP_LAST,
            depth=10
        )
        self.publisher = self.create_publisher(String, 'qos_topic', qos)
        self.timer = self.create_timer(1.0, self.timer_callback)
        self.count = 0
    def timer_callback(self):
        msg = String()
        msg.data = f"QoS Demo Message {self.count}"
        self.publisher.publish(msg)
        self.get_logger().info(f"Published: {msg.data}")
        self.count += 1
class QoSDemoSubscriber(Node):
    def __init__(self):
        super().__init__('qos_demo_subscriber')
        qos = QoSProfile(
            reliability=ReliabilityPolicy.RELIABLE,
            durability=DurabilityPolicy.VOLATILE,
            history=HistoryPolicy.KEEP_LAST,
            depth=10
        )
        self.subscription = self.create_subscription(
            String, 'qos_topic', self.listener_callback, qos)
    def listener_callback(self, msg):
        self.get_logger().info(f"Received: {msg.data}")
def main(args=None):
    rclpy.init(args=args)
    pub = QoSDemoPublisher()
    sub = QoSDemoSubscriber()
    executor = MultiThreadedExecutor()
    executor.add_node(pub)
    executor.add_node(sub)
    try:
        executor.spin()
    finally:
        pub.destroy_node()
        sub.destroy_node()
        rclpy.shutdown()
if __name__ == '__main__':
    main()
