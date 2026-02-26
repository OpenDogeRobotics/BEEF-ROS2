from launch import LaunchDescription
from launch_ros.actions import Node

def generate_launch_description():
    return LaunchDescription([
        Node(
            package='chapter04_interfaces_python',
            executable='student_publisher.py',
            name='student_publisher',
            output='screen'
        ),
        Node(
            package='chapter04_interfaces_python',
            executable='student_subscriber.py',
            name='student_subscriber',
            output='screen'
        ),
        Node(
            package='chapter04_interfaces_python',
            executable='add_two_ints_server.py',
            name='add_two_ints_server',
            output='screen'
        ),
        Node(
            package='chapter04_interfaces_python',
            executable='add_two_ints_client.py',
            name='add_two_ints_client',
            output='screen',
            arguments=['3', '5']
        ),
        Node(
            package='chapter04_interfaces_python',
            executable='count_until_server.py',
            name='count_until_server',
            output='screen'
        ),
        Node(
            package='chapter04_interfaces_python',
            executable='count_until_client.py',
            name='count_until_client',
            output='screen',
            arguments=['5', '1']
        )
    ]) 