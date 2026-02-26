import rclpy
from rclpy.node import Node
from geometry_msgs.msg import TransformStamped
from tf2_ros.static_transform_broadcaster import StaticTransformBroadcaster

class FixedFrameBroadcaster(Node):
    def __init__(self):
        super().__init__('fixed_frame_broadcaster')
        self.broadcaster = StaticTransformBroadcaster(self)
        t = TransformStamped()
        t.header.stamp = self.get_clock().now().to_msg()
        t.header.frame_id = 'world'
        t.child_frame_id = 'fixed_frame'
        t.transform.translation.x = 2.0
        t.transform.translation.y = 2.0
        t.transform.translation.z = 0.0
        t.transform.rotation.x = 0.0
        t.transform.rotation.y = 0.0
        t.transform.rotation.z = 0.0
        t.transform.rotation.w = 1.0
        self.broadcaster.sendTransform(t)
        self.get_logger().info('已发布固定帧 fixed_frame')
        rclpy.shutdown()

def main(args=None):
    rclpy.init(args=args)
    node = FixedFrameBroadcaster()
    rclpy.spin(node)

if __name__ == '__main__':
    main() 