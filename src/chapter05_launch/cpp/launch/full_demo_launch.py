#!/usr/bin/env python3

from launch import LaunchDescription
from launch_ros.actions import Node
from launch.actions import DeclareLaunchArgument, TimerAction
from launch.substitutions import LaunchConfiguration
from launch.conditions import IfCondition, UnlessCondition

def generate_launch_description():
    # 声明启动参数
    enable_timer_publisher_arg = DeclareLaunchArgument(
        'enable_timer_publisher',
        default_value='true',
        description='是否启用定时器发布者'
    )
    
    enable_service_server_arg = DeclareLaunchArgument(
        'enable_service_server',
        default_value='true',
        description='是否启用服务服务器'
    )
    
    enable_service_client_arg = DeclareLaunchArgument(
        'enable_service_client',
        default_value='true',
        description='是否启用服务客户端'
    )
    
    use_cpp_arg = DeclareLaunchArgument(
        'use_cpp',
        default_value='true',
        description='是否使用C++版本'
    )
    
    # 事件处理演示节点
    event_demo_cpp = Node(
        package='event_handling_demo',
        executable='event_demo_node',
        name='event_demo_node',
        parameters=[{
            'enable_timer': 'true',
            'timer_period': 1.0,
            'enable_service': 'true'
        }],
        condition=IfCondition(LaunchConfiguration('use_cpp')),
        output='screen'
    )
    
    event_demo_py = Node(
        package='event_handling_demo',
        executable='event_demo_node.py',
        name='event_demo_node',
        parameters=[{
            'enable_timer': 'true',
            'timer_period': 1.0,
            'enable_service': 'true'
        }],
        condition=UnlessCondition(LaunchConfiguration('use_cpp')),
        output='screen'
    )
    
    # 定时器发布者节点
    timer_publisher_cpp = Node(
        package='event_handling_demo',
        executable='timer_publisher',
        name='timer_publisher',
        parameters=[{
            'publish_frequency': 2.0,
            'message_prefix': 'Hello from timer'
        }],
        condition=IfCondition(LaunchConfiguration('enable_timer_publisher')),
        output='screen'
    )
    
    timer_publisher_py = Node(
        package='event_handling_demo',
        executable='timer_publisher.py',
        name='timer_publisher',
        parameters=[{
            'publish_frequency': 2.0,
            'message_prefix': 'Hello from timer'
        }],
        condition=IfCondition(LaunchConfiguration('enable_timer_publisher')),
        output='screen'
    )
    
    # 服务服务器节点
    service_server_cpp = Node(
        package='event_handling_demo',
        executable='service_server',
        name='service_server',
        parameters=[{
            'service_name': 'add_two_ints',
            'enable_logging': 'true'
        }],
        condition=IfCondition(LaunchConfiguration('enable_service_server')),
        output='screen'
    )
    
    service_server_py = Node(
        package='event_handling_demo',
        executable='service_server.py',
        name='service_server',
        parameters=[{
            'service_name': 'add_two_ints',
            'enable_logging': 'true'
        }],
        condition=IfCondition(LaunchConfiguration('enable_service_server')),
        output='screen'
    )
    
    # 服务客户端节点（延迟启动）
    service_client_cpp = TimerAction(
        period=3.0,
        actions=[
            Node(
                package='event_handling_demo',
                executable='service_client',
                name='service_client',
                parameters=[{
                    'service_name': 'add_two_ints',
                    'call_frequency': 1.0,
                    'a_value': 10,
                    'b_value': 20
                }],
                condition=IfCondition(LaunchConfiguration('enable_service_client')),
                output='screen'
            )
        ]
    )
    
    service_client_py = TimerAction(
        period=3.0,
        actions=[
            Node(
                package='event_handling_demo',
                executable='service_client.py',
                name='service_client',
                parameters=[{
                    'service_name': 'add_two_ints',
                    'call_frequency': 1.0,
                    'a_value': 10,
                    'b_value': 20
                }],
                condition=IfCondition(LaunchConfiguration('enable_service_client')),
                output='screen'
            )
        ]
    )
    
    return LaunchDescription([
        # 启动参数
        enable_timer_publisher_arg,
        enable_service_server_arg,
        enable_service_client_arg,
        use_cpp_arg,
        
        # 节点
        event_demo_cpp,
        event_demo_py,
        timer_publisher_cpp,
        timer_publisher_py,
        service_server_cpp,
        service_server_py,
        service_client_cpp,
        service_client_py
    ]) 