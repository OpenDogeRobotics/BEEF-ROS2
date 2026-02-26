#!/usr/bin/env python3
import sys
import rclpy
from rclpy.node import Node
from std_msgs.msg import String
from rosbag2_py import Writer, StorageOptions

class BagRecorder(Node):
    def __init__(self, topics):
        super().__init__('bag_recorder')
        self.writer = Writer()
        self.writer.open(StorageOptions(uri='my_recorded_bag', storage_id='sqlite3'))
        self.subs = []
        for topic in topics:
            sub = self.create_subscription(
                String,
                topic,
                lambda msg, t=topic: self.writer.write(t, msg, self.get_clock().now().nanoseconds),
                10
            )
            self.subs.append(sub)

def main():
    rclpy.init()
    if len(sys.argv) < 2:
        print('用法: record_bag.py <topic1> <topic2> ...')
        return
    topics = sys.argv[1:]
    node = BagRecorder(topics)
    rclpy.spin(node)
    rclpy.shutdown()

if __name__ == '__main__':
    main() 