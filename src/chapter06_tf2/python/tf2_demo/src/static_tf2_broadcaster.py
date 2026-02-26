import rclpy
from rclpy.node import Node
from geometry_msgs.msg import TransformStamped
from tf2_ros.static_transform_broadcaster import StaticTransformBroadcaster
import sys

class StaticTF2Broadcaster(Node):
    def __init__(self, args):
        super().__init__('static_tf2_broadcaster')
        self.broadcaster = StaticTransformBroadcaster(self)
        if len(args) < 8:
            self.get_logger().error('参数不足，需: child_frame x y z qx qy qz qw')
            sys.exit(1)
        t = TransformStamped()
        t.header.stamp = self.get_clock().now().to_msg()
        t.header.frame_id = 'world'
        t.child_frame_id = args[1]
        t.transform.translation.x = float(args[2])
        t.transform.translation.y = float(args[3])
        t.transform.translation.z = float(args[4])
        t.transform.rotation.x = float(args[5])
        t.transform.rotation.y = float(args[6])
        t.transform.rotation.z = float(args[7])
        t.transform.rotation.w = float(args[8])
        self.broadcaster.sendTransform(t)
        self.get_logger().info(f'发布静态变换: {args[1]}')

        # 仅发布一次即可
        rclpy.shutdown()

def main(args=None):
    rclpy.init(args=args)
    node = StaticTF2Broadcaster(sys.argv)
    rclpy.spin(node)

if __name__ == '__main__':
    main() 