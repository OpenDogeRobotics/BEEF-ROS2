import rclpy
from rclpy.node import Node

class DebugDemoNode(Node):
    def __init__(self):
        super().__init__('debug_demo_node')
        self.create_timer(1.0, self.timer_callback)

    def timer_callback(self):
        self.get_logger().info('定时日志：节点正在运行')

def main(args=None):
    rclpy.init(args=args)
    node = DebugDemoNode()
    rclpy.spin(node)
    node.destroy_node()
    rclpy.shutdown()

if __name__ == '__main__':
    main() 