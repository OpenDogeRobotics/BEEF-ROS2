#!/usr/bin/env python3
import os
from launch import LaunchDescription
from launch.actions import DeclareLaunchArgument, IncludeLaunchDescription
from launch.substitutions import LaunchConfiguration, PathJoinSubstitution
from launch_ros.actions import Node
from launch_ros.substitutions import FindPackageShare
from launch.launch_description_sources import PythonLaunchDescriptionSource

def generate_launch_description():
    # 获取包路径
    pkg_share = FindPackageShare('gazebo_robot_sim')
    
    # 声明参数
    world_file = LaunchConfiguration('world_file')
    use_sim_time = LaunchConfiguration('use_sim_time')
    urdf_file = LaunchConfiguration('urdf_file')
    
    # 启动Gazebo
    gazebo = IncludeLaunchDescription(
        PythonLaunchDescriptionSource([
            PathJoinSubstitution([
                FindPackageShare('gazebo_ros'),
                'launch',
                'gazebo.launch.py'
            ])
        ]),
        launch_arguments={
            'world': PathJoinSubstitution([pkg_share, 'worlds', world_file]),
            'use_sim_time': use_sim_time
        }.items()
    )
    
    # 启动机器人状态发布器
    robot_state_publisher = Node(
        package='robot_state_publisher',
        executable='robot_state_publisher',
        name='robot_state_publisher',
        output='screen',
        parameters=[{
            'use_sim_time': use_sim_time,
            'robot_description': PathJoinSubstitution([pkg_share, 'urdf', urdf_file])
        }],
        arguments=['--ros-args', '--log-level', 'debug']
    )
    
    # 启动关节状态发布器
    joint_state_publisher = Node(
        package='joint_state_publisher',
        executable='joint_state_publisher',
        name='joint_state_publisher',
        output='screen',
        parameters=[{'use_sim_time': use_sim_time}]
    )
    
    # 启动控制器管理器
    controller_manager = Node(
        package='controller_manager',
        executable='ros2_control_node',
        parameters=[
            PathJoinSubstitution([pkg_share, 'config', 'diff_drive_controller.yaml']),
            {'use_sim_time': use_sim_time}
        ],
        output='screen'
    )
    
    # 启动差速驱动控制器
    diff_drive_spawner = Node(
        package='controller_manager',
        executable='spawner',
        arguments=['diff_drive_controller'],
        output='screen'
    )
    
    # 启动关节状态广播器
    joint_broad_spawner = Node(
        package='controller_manager',
        executable='spawner',
        arguments=['joint_state_broadcaster'],
        output='screen'
    )
    
    # 启动RViz
    rviz = Node(
        package='rviz2',
        executable='rviz2',
        name='rviz2',
        output='screen',
        parameters=[{'use_sim_time': use_sim_time}],
        arguments=['-d', PathJoinSubstitution([pkg_share, 'config', 'robot_view.rviz'])]
    )
    
    # 启动机器人控制器节点
    robot_controller = Node(
        package='gazebo_robot_sim',
        executable='robot_controller.py',
        name='robot_controller',
        output='screen',
        parameters=[{'use_sim_time': use_sim_time}]
    )
    
    # 启动避障节点
    obstacle_avoider = Node(
        package='gazebo_robot_sim',
        executable='obstacle_avoider.py',
        name='obstacle_avoider',
        output='screen',
        parameters=[{'use_sim_time': use_sim_time}]
    )
    
    return LaunchDescription([
        DeclareLaunchArgument('world_file', default_value='empty_world.world'),
        DeclareLaunchArgument('use_sim_time', default_value='true'),
        DeclareLaunchArgument('urdf_file', default_value='my_robot.urdf.xacro'),
        gazebo,
        robot_state_publisher,
        joint_state_publisher,
        controller_manager,
        diff_drive_spawner,
        joint_broad_spawner,
        rviz,
        robot_controller,
        obstacle_avoider
    ]) 