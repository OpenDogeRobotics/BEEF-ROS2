#!/usr/bin/env python3
import sys
import rclpy
from rclpy.action import ActionClient
from rclpy.node import Node
from chapter04_interfaces_cpp.action import CountUntil

class CountUntilActionClient(Node):
    def __init__(self):
        super().__init__('count_until_client')
        self._action_client = ActionClient(self, CountUntil, 'count_until')

    def send_goal(self, count, step):
        goal_msg = CountUntil.Goal()
        goal_msg.count = count
        goal_msg.step = step
        self._action_client.wait_for_server()
        self.get_logger().info(f'发送目标: count={count}, step={step}')
        future = self._action_client.send_goal_async(goal_msg, feedback_callback=self.feedback_callback)
        rclpy.spin_until_future_complete(self, future)
        goal_handle = future.result()
        if not goal_handle.accepted:
            self.get_logger().error('目标被拒绝')
            return
        result_future = goal_handle.get_result_async()
        rclpy.spin_until_future_complete(self, result_future)
        result = result_future.result().result
        self.get_logger().info(f'最终结果: reached_number={result.reached_number}')

    def feedback_callback(self, feedback_msg):
        self.get_logger().info(f'收到反馈: current_number={feedback_msg.feedback.current_number}')

def main(args=None):
    rclpy.init(args=args)
    node = CountUntilActionClient()
    count = int(sys.argv[1]) if len(sys.argv) > 1 else 5
    step = int(sys.argv[2]) if len(sys.argv) > 2 else 1
    node.send_goal(count, step)
    node.destroy_node()
    rclpy.shutdown()

if __name__ == '__main__':
    main() 