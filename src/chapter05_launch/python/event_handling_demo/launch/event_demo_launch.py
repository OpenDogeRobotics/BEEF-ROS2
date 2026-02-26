#!/usr/bin/env python3

from launch import LaunchDescription
from launch_ros.actions import Node
from launch.actions import DeclareLaunchArgument
from launch.substitutions import LaunchConfiguration
from launch.conditions import IfCondition, UnlessCondition

def generate_launch_description():
    # 声明启动参数
    enable_timer_arg = DeclareLaunchArgument(
        'enable_timer',
        default_value='true',
        description='是否启用定时器功能'
    )
    
    timer_period_arg = DeclareLaunchArgument(
        'timer_period',
        default_value='1.0',
        description='定时器周期（秒）'
    )
    
    enable_service_arg = DeclareLaunchArgument(
        'enable_service',
        default_value='true',
        description='是否启用服务功能'
    )
    
    use_cpp_arg = DeclareLaunchArgument(
        'use_cpp',
        default_value='true',
        description='是否使用C++版本（false则使用Python版本）'
    )
    
    # 创建节点
    event_demo_cpp = Node(
        package='event_handling_demo',
        executable='event_demo_node',
        name='event_demo_node',
        parameters=[{
            'enable_timer': LaunchConfiguration('enable_timer'),
            'timer_period': LaunchConfiguration('timer_period'),
            'enable_service': LaunchConfiguration('enable_service')
        }],
        condition=IfCondition(LaunchConfiguration('use_cpp')),
        output='screen'
    )
    
    event_demo_py = Node(
        package='event_handling_demo',
        executable='event_demo_node.py',
        name='event_demo_node',
        parameters=[{
            'enable_timer': LaunchConfiguration('enable_timer'),
            'timer_period': LaunchConfiguration('timer_period'),
            'enable_service': LaunchConfiguration('enable_service')
        }],
        condition=UnlessCondition(LaunchConfiguration('use_cpp')),
        output='screen'
    )
    
    return LaunchDescription([
        enable_timer_arg,
        timer_period_arg,
        enable_service_arg,
        use_cpp_arg,
        event_demo_cpp,
        event_demo_py
    ]) 