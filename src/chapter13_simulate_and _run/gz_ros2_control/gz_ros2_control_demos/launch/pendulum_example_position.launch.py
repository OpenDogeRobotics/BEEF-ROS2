# Copyright 2024 ros2_control Development Team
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


# 文件说明：
# pendulum_example_position.launch.py
# 本启动文件用于在 Gazebo (ros_gz_sim) 中加载基于 ros2_control 的单摆（位置控制/position）示例，
# 包括：通过 xacro 生成 URDF、发布 robot_state、在 Gazebo 中生成实体、顺序启动控制器、
# 建立 /clock 仿真时钟桥接，并声明 use_sim_time 参数供下游节点使用。
#
# 使用要点：
# 1) 事件链顺序：Gazebo 生成实体 -> 启动 joint_state_broadcaster -> 启动 joint_trajectory_controller。
# 2) 通过 xacro 命令生成 robot_description，再由 robot_state_publisher 发布 TF 与关节树。
# 3) ros_gz_bridge 仅桥接 /clock 以便 ROS2 使用仿真时钟。

def generate_launch_description():
    """生成本示例的 LaunchDescription。

    - use_sim_time：是否使用仿真时钟。
    - 通过 xacro 生成 URDF，并设置给 robot_state_publisher。
    - 在 Gazebo 中按顺序生成实体与控制器，避免控制器提前加载失败。
    - 桥接 /clock，让 ROS 侧以仿真时钟运行。
    """
    # 启动参数：是否使用仿真时钟（/clock）
    use_sim_time = LaunchConfiguration('use_sim_time', default=True)

    # 通过 xacro 生成 URDF（写入到 robot_description 参数）
    # 注意：这里以 test_pendulum_position.xacro.urdf 为单摆（位置控制）示例
    # xacro 可在运行时展开宏，便于按需组合模型
    robot_description_content = Command(
        [
            PathJoinSubstitution([FindExecutable(name='xacro')]),
            ' ',
            PathJoinSubstitution(
                [FindPackageShare('gz_ros2_control_demos'),
                 'urdf', 'test_pendulum_position.xacro.urdf']
            ),
        ]
    )
    robot_description = {'robot_description': robot_description_content}
    # 控制器参数文件：决定控制器类型与其配置（此处为 position 示例）
    robot_controllers = PathJoinSubstitution(
        [
            FindPackageShare('gz_ros2_control_demos'),
            'config',
            'cart_controller_position.yaml',
        ]
    )

    # 发布 TF 树与 /robot_description（即 URDF 内容）
    node_robot_state_publisher = Node(
        package='robot_state_publisher',
        executable='robot_state_publisher',
        output='screen',
        parameters=[robot_description]
    )

    # 在 Gazebo 中根据 /robot_description 生成实体
    gz_spawn_entity = Node(
        package='ros_gz_sim',
        executable='create',
        output='screen',
        arguments=['-topic', 'robot_description',
                   '-name', 'cart', '-allow_renaming', 'true'],
    )

    # 先启动关节状态广播器（提供 /joint_states）
    joint_state_broadcaster_spawner = Node(
        package='controller_manager',
        executable='spawner',
        arguments=['joint_state_broadcaster'],
    )
    # 再启动关节轨迹控制器（position 控制）并加载参数文件
    joint_trajectory_controller_spawner = Node(
        package='controller_manager',
        executable='spawner',
        arguments=[
            'joint_trajectory_controller',
            '--param-file',
            robot_controllers,
            ],
    )

    # 桥接 Gazebo 的 /clock 到 ROS2（使 use_sim_time 生效）
    bridge = Node(
        package='ros_gz_bridge',
        executable='parameter_bridge',
        arguments=['/clock@rosgraph_msgs/msg/Clock[gz.msgs.Clock'],
        output='screen'
    )

    return LaunchDescription([
        # 启动 Gazebo 空世界（-r 自动运行，-v 1 日志等级，empty.sdf 空场景）
        IncludeLaunchDescription(
            PythonLaunchDescriptionSource(
                [PathJoinSubstitution([FindPackageShare('ros_gz_sim'),
                                       'launch',
                                       'gz_sim.launch.py'])]),
            launch_arguments=[('gz_args', [' -r -v 1 empty.sdf'])]),
        # 事件链：Gazebo 生成实体后，启动 joint_state_broadcaster
        RegisterEventHandler(
            event_handler=OnProcessExit(
                target_action=gz_spawn_entity,
                on_exit=[joint_state_broadcaster_spawner],
            )
        ),
        # 事件链：joint_state_broadcaster 启动后，再启动 joint_trajectory_controller
        RegisterEventHandler(
            event_handler=OnProcessExit(
                target_action=joint_state_broadcaster_spawner,
                on_exit=[joint_trajectory_controller_spawner],
            )
        ),
        # 桥接时钟与核心节点
        bridge,
        node_robot_state_publisher,
        gz_spawn_entity,
        # 启动参数声明：向外暴露 use_sim_time
        DeclareLaunchArgument(
            'use_sim_time',
            default_value=use_sim_time,
            description='If true, use simulated clock'),
    ])
