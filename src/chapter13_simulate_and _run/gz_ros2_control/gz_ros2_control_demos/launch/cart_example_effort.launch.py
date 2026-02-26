# Copyright 2021 Open Source Robotics Foundation, Inc.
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
文件: cart_example_effort.launch.py
简介: 小车（cart）关节力矩控制示例。使用 xacro 生成 URDF，加载 robot_state_publisher，Gazebo 生成实体，并按顺序启动关节状态广播器与关节轨迹控制器；包含仿真时钟桥接。
"""
def generate_launch_description():
    # 启动参数
    use_sim_time = LaunchConfiguration('use_sim_time', default=True)  # 是否使用仿真时钟（/clock）
    gz_args = LaunchConfiguration('gz_args', default='')  # 传入 Gazebo 启动参数（可选）

    # 通过 xacro 获取 URDF，生成 /robot_description
    robot_description_content = Command(
        [
            PathJoinSubstitution([FindExecutable(name='xacro')]),
            ' ',
            PathJoinSubstitution(
                [FindPackageShare('gz_ros2_control_demos'),
                 'urdf', 'test_cart_effort.xacro.urdf']
            ),
        ]
    )
    robot_description = {'robot_description': robot_description_content}

    # 控制器参数文件路径（Effort 模式）
    robot_controllers = PathJoinSubstitution(
        [
            FindPackageShare('gz_ros2_control_demos'),
            'config',
            'cart_controller_effort.yaml',
        ]
    )

    # 发布机器人状态（TF、关节）
    node_robot_state_publisher = Node(
        package='robot_state_publisher',
        executable='robot_state_publisher',
        output='screen',
        parameters=[robot_description]
    )

    # 在 Gazebo 中生成机器人实体，来源为 /robot_description
    gz_spawn_entity = Node(
        package='ros_gz_sim',
        executable='create',
        output='screen',
        arguments=['-topic', 'robot_description',
                   '-name', 'cart', '-allow_renaming', 'true'],
    )

    # 依次启动控制器：先广播器，再轨迹控制器
    joint_state_broadcaster_spawner = Node(
        package='controller_manager',
        executable='spawner',
        arguments=['joint_state_broadcaster'],
    )
    joint_trajectory_controller_spawner = Node(
        package='controller_manager',
        executable='spawner',
        arguments=[
            'joint_trajectory_controller',
            '--param-file',
            robot_controllers,
            ],
    )

    # 时钟桥接：Gazebo -> ROS 2（/clock）
    bridge = Node(
        package='ros_gz_bridge',
        executable='parameter_bridge',
        arguments=['/clock@rosgraph_msgs/msg/Clock[gz.msgs.Clock'],
        output='screen'
    )

    return LaunchDescription([
        # 启动 Gazebo 环境（可传入额外 gz_args），-r 自动运行 -v 1 降低日志级别，加载空世界
        IncludeLaunchDescription(
            PythonLaunchDescriptionSource(
                [PathJoinSubstitution([FindPackageShare('ros_gz_sim'),
                                       'launch',
                                       'gz_sim.launch.py'])]),
            launch_arguments=[('gz_args', [gz_args, ' -r -v 1 empty.sdf'])]),
        # 事件链：实体创建后 -> 启动关节状态广播器
        RegisterEventHandler(
            event_handler=OnProcessExit(
                target_action=gz_spawn_entity,
                on_exit=[joint_state_broadcaster_spawner],
            )
        ),
        # 事件链：广播器就绪后 -> 启动轨迹控制器
        RegisterEventHandler(
            event_handler=OnProcessExit(
                target_action=joint_state_broadcaster_spawner,
                on_exit=[joint_trajectory_controller_spawner],
            )
        ),
        bridge,
        node_robot_state_publisher,
        gz_spawn_entity,
        # 启动参数声明
        DeclareLaunchArgument(
            'use_sim_time',
            default_value=use_sim_time,
            description='如果为真，使用仿真时钟'),
    ])
