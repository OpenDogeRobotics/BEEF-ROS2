from launch import LaunchDescription
from launch_ros.actions import Node

def generate_launch_description():
    return LaunchDescription([
        Node(
            package='rosbag2_cpp_demo',
            executable='record_bag',
            name='record_bag',
            output='screen',
            arguments=['<topic1>', '<topic2>']
        )
    ]) 