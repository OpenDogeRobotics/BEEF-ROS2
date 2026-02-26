import os
from launch import LaunchDescription
from launch.actions import DeclareLaunchArgument
from launch.substitutions import LaunchConfiguration
from launch_ros.actions import Node
from ament_index_python.packages import get_package_share_directory

def generate_launch_description():
    pkg_share = get_package_share_directory('tf2_demo_python')
    use_sim_time = LaunchConfiguration('use_sim_time')
    declare_use_sim_time_cmd = DeclareLaunchArgument(
        'use_sim_time',
        default_value='false',
        description='Use simulation (Gazebo) clock if true')

    turtlesim_node = Node(
        package='turtlesim',
        executable='turtlesim_node',
        name='turtlesim',
        output='screen')

    turtle1_tf2_broadcaster = Node(
        package='tf2_demo_python',
        executable='dynamic_tf2_broadcaster.py',
        name='turtle1_tf2_broadcaster',
        parameters=[{'turtlename': 'turtle1'}],
        output='screen')

    turtle2_tf2_broadcaster = Node(
        package='tf2_demo_python',
        executable='dynamic_tf2_broadcaster.py',
        name='turtle2_tf2_broadcaster',
        parameters=[{'turtlename': 'turtle2'}],
        output='screen')

    fixed_frame_broadcaster = Node(
        package='tf2_demo_python',
        executable='fixed_frame_broadcaster.py',
        name='fixed_frame_broadcaster',
        output='screen')

    tf2_listener = Node(
        package='tf2_demo_python',
        executable='tf2_listener.py',
        name='tf2_listener',
        output='screen')

    static_tf2_broadcaster = Node(
        package='tf2_demo_python',
        executable='static_tf2_broadcaster.py',
        name='static_tf2_broadcaster',
        arguments=['mystaticturtle', '0', '0', '1', '0', '0', '0', '1'],
        output='screen')

    rviz_config_file = os.path.join(pkg_share, '../cpp/tf2_demo/rviz/tf2_demo.rviz')
    rviz_node = Node(
        package='rviz2',
        executable='rviz2',
        name='rviz2',
        arguments=['-d', rviz_config_file],
        parameters=[{'use_sim_time': use_sim_time}],
        output='screen')

    return LaunchDescription([
        declare_use_sim_time_cmd,
        turtlesim_node,
        turtle1_tf2_broadcaster,
        turtle2_tf2_broadcaster,
        fixed_frame_broadcaster,
        tf2_listener,
        static_tf2_broadcaster,
        rviz_node
    ]) 