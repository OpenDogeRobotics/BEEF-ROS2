import rclpy
from rclpy.node import Node
from tf2_ros.buffer import Buffer
from tf2_ros.transform_listener import TransformListener
from geometry_msgs.msg import TransformStamped
from rclpy.time import Time

class TF2Listener(Node):
    def __init__(self):
        super().__init__('tf2_listener')
        self.tf_buffer = Buffer()
        self.tf_listener = TransformListener(self.tf_buffer, self)
        self.timer = self.create_timer(1.0, self.on_timer)

    def on_timer(self):
        try:
            t = Time()
            trans = self.tf_buffer.lookup_transform('world', 'turtle1', t)
            self.get_logger().info(f"world->turtle1: x={trans.transform.translation.x:.2f}, y={trans.transform.translation.y:.2f}")
        except Exception as e:
            self.get_logger().warn(f"未获取到变换: {e}")

def main(args=None):
    rclpy.init(args=args)
    node = TF2Listener()
    rclpy.spin(node)
    node.destroy_node()
    rclpy.shutdown()

if __name__ == '__main__':
    main() 