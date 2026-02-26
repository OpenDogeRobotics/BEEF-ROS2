# Copyright 2025 Open Source Robotics Foundation, Inc.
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
# cart_example_ft_sensor.launch.py
# 本启动文件用于在 Gazebo (ros_gz_sim) 中加载“推车 + 力/力矩（FT）传感器”示例，
# 包括：通过 xacro 生成 URDF、发布 robot_state、在 Gazebo 中生成实体、顺序启动 joint_state_broadcaster、
# joint_trajectory_controller 与 force_torque_sensor_broadcaster，桥接 /clock，并支持自定义 gz_args/world。
#
# 使用要点：
# 1) 事件链顺序：Gazebo 生成实体 -> joint_state_broadcaster -> joint_trajectory_controller -> force_torque_sensor_broadcaster。
# 2) 通过 xacro 命令生成 robot_description，再由 robot_state_publisher 发布 TF 与关节树。
# 3) 通过 gz_args 与特定 world（empty_ft_sensor.sdf）启动仿真环境；可覆盖 gz_args 以追加可视化/调试参数。
# 4) ros_gz_bridge 仅桥接 /clock 以便 ROS2 使用仿真时钟。

def generate_launch_description():
    """生成含 FT 传感器的推车示例 LaunchDescription。

    - use_sim_time：是否使用仿真时钟。
    - gz_args：转发给 gz_sim 的额外启动参数（例如 GUI、日志等级等）。
    - 通过 xacro 生成 URDF，并设置给 robot_state_publisher。
    - 在 Gazebo 中按顺序生成实体与控制器，避免控制器提前加载失败。
    - 桥接 /clock，让 ROS 侧以仿真时钟运行。
    """
    # 启动参数
    use_sim_time = LaunchConfiguration('use_sim_time', default=True)
    gz_args = LaunchConfiguration('gz_args', default='')

    # 通过 xacro 生成 URDF（写入到 robot_description 参数）
    # 模型文件：test_cart_ft_sensor.xacro.urdf
    robot_description_content = Command(
        [
            PathJoinSubstitution([FindExecutable(name='xacro')]),
            ' ',
            PathJoinSubstitution(
                [FindPackageShare('gz_ros2_control_demos'),
                 'urdf', 'test_cart_ft_sensor.xacro.urdf']
            ),
        ]
    )
    robot_description = {'robot_description': robot_description_content}
    # 控制器参数文件：包含 joint_trajectory_controller 与 force_torque_sensor_broadcaster 配置
    robot_controllers = PathJoinSubstitution(
        [
            FindPackageShare('gz_ros2_control_demos'),
            'config',
            'cart_controller_ft_sensor.yaml',
        ]
    )

    # 指定用于仿真的世界文件，包含用于 F/T 传感的空场景设置
    gazebo_world = PathJoinSubstitution(
        [
            FindPackageShare('gz_ros2_control_demos'),
            'worlds',
            'empty_ft_sensor.sdf',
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

    # 控制器顺序加载
    # 1) joint_state_broadcaster：提供 /joint_states
    joint_state_broadcaster_spawner = Node(
        package='controller_manager',
        executable='spawner',
        arguments=['joint_state_broadcaster',
                   ],
    )
    # 2) joint_trajectory_controller：执行轨迹/命令控制
    joint_trajectory_controller_spawner = Node(
        package='controller_manager',
        executable='spawner',
        arguments=[
            'joint_trajectory_controller',
            '--param-file',
            robot_controllers,
            ],
    )

    # 3) 力/力矩传感器广播器
    force_torque_sensor_broadcaster = Node(
        package='controller_manager',
        executable='spawner',
        arguments=[
            'force_torque_sensor_broadcaster',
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
        # 启动 Gazebo，拼接用户传入的 gz_args，并加载指定 world
        IncludeLaunchDescription(
            PythonLaunchDescriptionSource(
                [PathJoinSubstitution([FindPackageShare('ros_gz_sim'),
                                       'launch',
                                       'gz_sim.launch.py'])]),
            launch_arguments=[('gz_args', [gz_args, ' -r -v 1 ', gazebo_world])]),
        # 事件链：Gazebo 生成实体后 -> joint_state_broadcaster
        RegisterEventHandler(
            event_handler=OnProcessExit(
                target_action=gz_spawn_entity,
                on_exit=[joint_state_broadcaster_spawner],
            )
        ),
        # 事件链：joint_state_broadcaster -> joint_trajectory_controller
        RegisterEventHandler(
            event_handler=OnProcessExit(
                target_action=joint_state_broadcaster_spawner,
                on_exit=[joint_trajectory_controller_spawner],
            )
        ),
        # 事件链：joint_trajectory_controller -> force_torque_sensor_broadcaster
        RegisterEventHandler(
            event_handler=OnProcessExit(
                target_action=joint_trajectory_controller_spawner,
                on_exit=[force_torque_sensor_broadcaster],
            )
        ),
        # 桥接时钟与核心节点
        bridge,
        node_robot_state_publisher,
        gz_spawn_entity,
        # 启动参数声明
        DeclareLaunchArgument(
            'use_sim_time',
            default_value=use_sim_time,
            description='If true, use simulated clock'),
    ])
