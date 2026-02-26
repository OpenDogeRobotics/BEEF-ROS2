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

"""
文件: ackermann_drive_example.launch.py
简介: 启动 Ackermann 转向演示，包括 Gazebo 仿真、robot_state_publisher、控制器 spawner 与桥接。
"""
from launch import LaunchDescription
from launch.actions import DeclareLaunchArgument, IncludeLaunchDescription, OpaqueFunction
from launch.actions import RegisterEventHandler
from launch.event_handlers import OnProcessExit
from launch.launch_description_sources import PythonLaunchDescriptionSource
from launch.substitutions import Command, FindExecutable, LaunchConfiguration, PathJoinSubstitution

from launch_ros.actions import Node
from launch_ros.substitutions import FindPackageShare


def generate_launch_description():
    # Launch Arguments
    use_sim_time = LaunchConfiguration('use_sim_time', default=True)  # 是否使用仿真时钟（/clock）

    def robot_state_publisher(context):
        """通过 xacro 生成 robot_description 并启动 robot_state_publisher。"""
        performed_description_format = LaunchConfiguration('description_format').perform(context)  # 解析传入的机器人描述格式（urdf/sdf）
        # Get URDF or SDF via xacro
        # 通过 xacro 可执行文件生成机器人描述
        robot_description_content = Command(
            [
                PathJoinSubstitution([FindExecutable(name='xacro')]),
                ' ',
                PathJoinSubstitution([
                    FindPackageShare('gz_ros2_control_demos'),
                    performed_description_format,
                    f'test_ackermann_drive.xacro.{performed_description_format}'
                ]),
            ]
        )
        robot_description = {'robot_description': robot_description_content}
        node_robot_state_publisher = Node(
            package='robot_state_publisher',
            executable='robot_state_publisher',
            output='screen',
            parameters=[robot_description]  # 将 robot_description 注入参数，发布 TF 与机器人模型
        )
        return [node_robot_state_publisher]

    # 控制器参数文件路径（Ackermann 转向控制器）
    robot_controllers = PathJoinSubstitution(
        [
            FindPackageShare('gz_ros2_control_demos'),
            'config',
            'ackermann_drive_controller.yaml',
        ]
    )

    # 在 Gazebo 中根据 /robot_description 生成实体
    gz_spawn_entity = Node(
        package='ros_gz_sim',
        executable='create',
        output='screen',
        arguments=['-topic', 'robot_description', '-name',
                   'ackermann', '-allow_renaming', 'true'],
    )

    # 先启动关节状态广播器（必须先于其他控制器）
    joint_state_broadcaster_spawner = Node(
        package='controller_manager',
        executable='spawner',
        arguments=['joint_state_broadcaster'],
    )
    # 启动 Ackermann 转向控制器，并进行必要的话题重映射
    ackermann_steering_controller_spawner = Node(
        package='controller_manager',
        executable='spawner',
        arguments=['ackermann_steering_controller',
                   '--param-file',
                   robot_controllers,
                   '--controller-ros-args',
                   '-r /ackermann_steering_controller/tf_odometry:=/tf',  # 将控制器内部 tf_odometry 重映射到 /tf
                   '--controller-ros-args',
                   '-r /ackermann_steering_controller/reference:=/cmd_vel'  # 将参考指令重映射为标准 /cmd_vel
                   ],
    )

    # 时钟桥接：Gazebo -> ROS 2（/clock）
    bridge = Node(
        package='ros_gz_bridge',
        executable='parameter_bridge',
        arguments=['/clock@rosgraph_msgs/msg/Clock[gz.msgs.Clock'],
        output='screen'
    )

    ld = LaunchDescription([
        bridge,  # 先启动桥接，保证 /clock 可用
        # Launch gazebo environment
        IncludeLaunchDescription(
            PythonLaunchDescriptionSource(
                [PathJoinSubstitution([FindPackageShare('ros_gz_sim'),
                                       'launch',
                                       'gz_sim.launch.py'])]),
            launch_arguments=[('gz_args', [' -r -v 1 empty.sdf'])]  # -r 自动运行，-v 1 最小化 GUI 输出，加载空世界
        ),
        # 事件链：Gazebo 创建实体后 -> 启动关节状态广播器
        RegisterEventHandler(
            event_handler=OnProcessExit(
                target_action=gz_spawn_entity,
                on_exit=[joint_state_broadcaster_spawner],
            )
        ),
        # 事件链：关节状态广播器启动后 -> 启动 Ackermann 控制器
        RegisterEventHandler(
            event_handler=OnProcessExit(
                target_action=joint_state_broadcaster_spawner,
                on_exit=[ackermann_steering_controller_spawner],
            )
        ),
        gz_spawn_entity,
        # Launch Arguments
        DeclareLaunchArgument(
            'use_sim_time',
            default_value=use_sim_time,
            description='If true, use simulated clock'  # 是否启用仿真时钟
        ),
        DeclareLaunchArgument(
            'description_format',
            default_value='urdf',
            description='Robot description format to use, urdf or sdf'  # 机器人描述格式（urdf/sdf）
        ),
    ])
    # 通过 OpaqueFunction 在运行时注入 robot_state_publisher 节点
    ld.add_action(OpaqueFunction(function=robot_state_publisher))
    return ld
