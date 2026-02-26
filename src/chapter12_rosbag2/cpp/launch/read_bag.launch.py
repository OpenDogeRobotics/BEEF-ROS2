from launch import LaunchDescription
from launch_ros.actions import Node

def generate_launch_description():
    return LaunchDescription([
        Node(
            package='rosbag2_cpp_demo',
            executable='read_bag',
            name='read_bag',
            output='screen',
            arguments=['<bag文件路径>']
        )
    ]) 