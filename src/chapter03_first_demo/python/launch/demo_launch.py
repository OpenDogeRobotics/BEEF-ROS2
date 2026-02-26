from launch import LaunchDescription
from launch_ros.actions import Node

def generate_launch_description():
    return LaunchDescription([
        Node(
            package='chapter03_first_demo_python',
            executable='talker.py',
            name='talker',
            output='screen'
        ),
        Node(
            package='chapter03_first_demo_python',
            executable='listener.py',
            name='listener',
            output='screen'
        )
    ]) 