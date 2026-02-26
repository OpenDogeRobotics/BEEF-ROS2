from launch import LaunchDescription
from launch_ros.actions import Node

def generate_launch_description():
    return LaunchDescription([
        Node(
            package='chapter09_testing_debugging_python',
            executable='debug_demo.py',
            name='debug_demo_node',
            output='screen'
        )
    ]) 