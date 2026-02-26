#!/usr/bin/env python3
import rclpy
from rclpy.action import ActionServer
from rclpy.node import Node
from chapter04_interfaces_cpp.action import CountUntil

class CountUntilActionServer(Node):
    def __init__(self):
        super().__init__('count_until_server')
        self._action_server = ActionServer(
            self,
            CountUntil,
            'count_until',
            self.execute_callback)
        self.get_logger().info('CountUntil Action服务端已启动')

    def execute_callback(self, goal_handle):
        self.get_logger().info(f'收到目标: count={goal_handle.request.count}, step={goal_handle.request.step}')
        feedback_msg = CountUntil.Feedback()
        for i in range(1, goal_handle.request.count + 1):
            feedback_msg.current_number = i
            goal_handle.publish_feedback(feedback_msg)
            self.get_logger().info(f'进度: {i}/{goal_handle.request.count}')
            self.get_clock().sleep_for(rclpy.duration.Duration(seconds=goal_handle.request.step))
        goal_handle.succeed()
        result = CountUntil.Result()
        result.reached_number = goal_handle.request.count
        return result

def main(args=None):
    rclpy.init(args=args)
    node = CountUntilActionServer()
    rclpy.spin(node)
    node.destroy_node()
    rclpy.shutdown()

if __name__ == '__main__':
    main() 