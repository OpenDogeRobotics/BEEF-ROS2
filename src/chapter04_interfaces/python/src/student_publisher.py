#!/usr/bin/env python3
import rclpy
from rclpy.node import Node
from chapter04_interfaces_cpp.msg import Student

class StudentPublisher(Node):
    def __init__(self):
        super().__init__('student_publisher')
        self.publisher_ = self.create_publisher(Student, 'student_topic', 10)
        self.timer = self.create_timer(1.0, self.timer_callback)
        self.count = 0

    def timer_callback(self):
        msg = Student()
        msg.name = f'张三_{self.count}'
        msg.age = 20 + self.count
        msg.height = 170.0 + self.count
        self.publisher_.publish(msg)
        self.get_logger().info(f'发布: name={msg.name}, age={msg.age}, height={msg.height}')
        self.count += 1

def main(args=None):
    rclpy.init(args=args)
    node = StudentPublisher()
    rclpy.spin(node)
    node.destroy_node()
    rclpy.shutdown()

if __name__ == '__main__':
    main() 