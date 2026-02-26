# Copyright 2024 Open Source Robotics Foundation, Inc.
#
# Licensed under the Apache License, Version 2.0 (the "License");
# you may not use this file except in compliance with the License.
# You may obtain a copy of the License at
#
#     http://www.apache.org/licenses/LICENSE-2.0
#
# Unless required by applicable law or agreed to in writing, software
# distributed under the License is distributed on an "AS IS" BASIS,
# WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
# See the License for the specific language governing permissions and
# limitations under the License.

from launch import LaunchDescription
from launch.actions import DeclareLaunchArgument, IncludeLaunchDescription
from launch.actions import RegisterEventHandler
from launch.event_handlers import OnProcessExit
from launch.launch_description_sources import PythonLaunchDescriptionSource
from launch.substitutions import Command, FindExecutable, LaunchConfiguration, PathJoinSubstitution

from launch_ros.actions import Node
from launch_ros.substitutions import FindPackageShare


"""
文件: mecanum_drive_example.launch.py
简介: 麦克纳姆轮驱动示例。加载 robot_state_publisher、Gazebo 实体、关节状态广播器与麦轮驱动控制器，并进行必要重映射与时钟桥接。
"""

def generate_launch_description():
    # 启动参数
    use_sim_time = LaunchConfiguration('use_sim_time', default=True)  # 是否使用仿真时钟

    # 通过 xacro 获取 URDF
    robot_description_content = Command(
        [
            PathJoinSubstitution([FindExecutable(name='xacro')]),
            ' ',
            PathJoinSubstitution(
                [FindPackageShare('gz_ros2_control_demos'),
                 'urdf', 'test_mecanum_drive.xacro.urdf']
            ),
        ]
    )
    robot_description = {'robot_description': robot_description_content}

    # 控制器参数（mecanum）
    robot_controllers = PathJoinSubstitution(
        [
            FindPackageShare('gz_ros2_control_demos'),
            'config',
            'mecanum_drive_controller.yaml',
        ]
    )

    # RSP
    node_robot_state_publisher = Node(
        package='robot_state_publisher',
        executable='robot_state_publisher',
        output='screen',
        parameters=[robot_description]
    )

    # Gazebo 创建实体
    gz_spawn_entity = Node(
        package='ros_gz_sim',
        executable='create',
        output='screen',
        arguments=['-topic', 'robot_description',
                   '-name', 'mecanum_vehicle', '-allow_renaming', 'true'],
    )

    # 控制器 spawner：先 JSB，再 mecanum_drive_controller
    joint_state_broadcaster_spawner = Node(
        package='controller_manager',
        executable='spawner',
        arguments=['joint_state_broadcaster'],
    )
    mecanum_drive_controller_spawner = Node(
        package='controller_manager',
        executable='spawner',
        arguments=[
            'mecanum_drive_controller',
            '--param-file',
            robot_controllers,
            '--controller-ros-args',
            '-r /mecanum_drive_controller/tf_odometry:=/tf',  # 重映射内部 tf 到标准 /tf
            '--controller-ros-args',
            '-r /mecanum_drive_controller/reference:=/cmd_vel',  # 重映射参考输入为 /cmd_vel
        ],
    )

    # 桥接 /clock
    bridge = Node(
        package='ros_gz_bridge',
        executable='parameter_bridge',
        arguments=['/clock@rosgraph_msgs/msg/Clock[gz.msgs.Clock'],
        output='screen'
    )

    return LaunchDescription([
        # 启动 Gazebo 空世界
        IncludeLaunchDescription(
            PythonLaunchDescriptionSource(
                [PathJoinSubstitution([FindPackageShare('ros_gz_sim'),
                                       'launch',
                                       'gz_sim.launch.py'])]),
            launch_arguments=[('gz_args', [' -r -v 1 empty.sdf'])]),
        # 事件链：实体创建 -> JSB -> 麦轮控制器
        RegisterEventHandler(
            event_handler=OnProcessExit(
                target_action=gz_spawn_entity,
                on_exit=[joint_state_broadcaster_spawner],
            )
        ),
        RegisterEventHandler(
            event_handler=OnProcessExit(
                target_action=joint_state_broadcaster_spawner,
                on_exit=[mecanum_drive_controller_spawner],
            )
        ),
        bridge,
        node_robot_state_publisher,
        gz_spawn_entity,
        # 启动参数
        DeclareLaunchArgument(
            'use_sim_time',
            default_value=use_sim_time,
            description='如果为真，使用仿真时钟'),
    ])
