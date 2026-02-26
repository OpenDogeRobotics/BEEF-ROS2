#!/usr/bin/env python3

import os
from launch import LaunchDescription
from launch.actions import DeclareLaunchArgument
from launch.substitutions import LaunchConfiguration
from launch_ros.actions import Node
from ament_index_python.packages import get_package_share_directory

def generate_launch_description():
    # 获取包的共享目录
    pkg_share = get_package_share_directory('tf2_demo')
    
    # Launch参数
    use_sim_time = LaunchConfiguration('use_sim_time')
    
    # 声明launch参数
    declare_use_sim_time_cmd = DeclareLaunchArgument(
        'use_sim_time',
        default_value='false',
        description='Use simulation (Gazebo) clock if true')
    
    # 启动turtlesim
    turtlesim_node = Node(
        package='turtlesim',
        executable='turtlesim_node',
        name='turtlesim',
        output='screen')
    
    # 启动turtle1的TF2广播器
    turtle1_tf2_broadcaster = Node(
        package='tf2_demo',
        executable='dynamic_tf2_broadcaster',
        name='turtle1_tf2_broadcaster',
        parameters=[{'turtlename': 'turtle1'}],
        output='screen')
    
    # 启动turtle2的TF2广播器
    turtle2_tf2_broadcaster = Node(
        package='tf2_demo',
        executable='dynamic_tf2_broadcaster',
        name='turtle2_tf2_broadcaster',
        parameters=[{'turtlename': 'turtle2'}],
        output='screen')
    
    # 启动固定帧广播器
    fixed_frame_broadcaster = Node(
        package='tf2_demo',
        executable='fixed_frame_broadcaster',
        name='fixed_frame_broadcaster',
        output='screen')
    
    # 启动TF2监听器
    tf2_listener = Node(
        package='tf2_demo',
        executable='tf2_listener',
        name='tf2_listener',
        output='screen')
    
    # 启动静态变换广播器
    static_tf2_broadcaster = Node(
        package='tf2_demo',
        executable='static_tf2_broadcaster',
        name='static_tf2_broadcaster',
        arguments=['mystaticturtle', '0', '0', '1', '0', '0', '0'],
        output='screen')
    
    # 启动RViz2
    rviz_config_file = os.path.join(pkg_share, 'rviz', 'tf2_demo.rviz')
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