from launch import LaunchDescription
from launch_ros.actions import Node

def generate_launch_description():
    return LaunchDescription([
        Node(
            package='cpp_interface_demo',
            executable='student_publisher',
            name='student_publisher'
        ),
        Node(
            package='cpp_interface_demo',
            executable='student_subscriber',
            name='student_subscriber'
        ),
        Node(
            package='cpp_interface_demo',
            executable='add_server',
            name='add_two_ints_server'
        ),
        Node(
            package='cpp_interface_demo',
            executable='count_server',
            name='count_until_server'
        )
    ]) 