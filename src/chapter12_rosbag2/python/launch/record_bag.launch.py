from launch import LaunchDescription
from launch_ros.actions import Node

def generate_launch_description():
    return LaunchDescription([
        Node(
            package='rosbag2_python_demo',
            executable='record_bag.py',
            name='record_bag',
            output='screen',
            arguments=['<topic1>', '<topic2>']
        )
    ]) 