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
#
# Author: Denis Stogl (Stogl Robotics Consulting)
#

from launch import LaunchDescription
from launch.actions import DeclareLaunchArgument, IncludeLaunchDescription
from launch.actions import RegisterEventHandler
from launch.event_handlers import OnProcessExit
from launch.launch_description_sources import PythonLaunchDescriptionSource
from launch.substitutions import Command, FindExecutable, LaunchConfiguration, PathJoinSubstitution

from launch_ros.actions import Node
from launch_ros.substitutions import FindPackageShare


# 文件说明：
# gripper_mimic_joint_example_position.launch.py
# 本启动文件用于在 Gazebo (ros_gz_sim) 中加载含 mimic 关节的夹爪（位置控制/position）示例，
# 包括：通过 xacro 生成 URDF、发布 robot_state、在 Gazebo 中生成实体、顺序启动 joint_state_broadcaster 与 gripper_controller，
# 桥接 /clock，并声明 use_sim_time 参数。
#
# 使用要点：
# 1) 事件链顺序：Gazebo 生成实体 -> joint_state_broadcaster -> gripper_controller。
# 2) mimic 关节通过 URDF 中的 mimic 标签定义，被动跟随主关节运动。
# 3) ros_gz_bridge 仅桥接 /clock 以便 ROS2 使用仿真时钟。

def generate_launch_description():
    """生成 mimic 夹爪（position 控制）示例的 LaunchDescription。

    - use_sim_time：是否使用仿真时钟。
    - 通过 xacro 生成 URDF，并设置给 robot_state_publisher。
    - 在 Gazebo 中按顺序生成实体与控制器。
    - 桥接 /clock，让 ROS 侧以仿真时钟运行。
    """
    # 启动参数
    use_sim_time = LaunchConfiguration('use_sim_time', default=True)

    # 通过 xacro 生成 URDF
    # 模型文件：test_gripper_mimic_joint_position.xacro.urdf
    robot_description_content = Command(
        [
            PathJoinSubstitution([FindExecutable(name='xacro')]),
            ' ',
            PathJoinSubstitution(
                [FindPackageShare('gz_ros2_control_demos'),
                 'urdf', 'test_gripper_mimic_joint_position.xacro.urdf']
            ),
        ]
    )
    robot_description = {'robot_description': robot_description_content}
    # 控制器参数文件：gripper_controller（position）配置
    robot_controllers = PathJoinSubstitution(
        [
            FindPackageShare('gz_ros2_control_demos'),
            'config',
            'gripper_controller_position.yaml',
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
        arguments=['-topic', 'robot_description', '-name',
                   'gripper', '-allow_renaming', 'true'],
    )

    # 先启动关节状态广播器
    joint_state_broadcaster_spawner = Node(
        package='controller_manager',
        executable='spawner',
        arguments=['joint_state_broadcaster'],
    )
    # 再启动夹爪控制器（position 控制）并加载参数
    gripper_controller_spawner = Node(
        package='controller_manager',
        executable='spawner',
        arguments=[
            'gripper_controller',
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
        # 启动 Gazebo 空世界
        IncludeLaunchDescription(
            PythonLaunchDescriptionSource(
                [PathJoinSubstitution([FindPackageShare('ros_gz_sim'),
                                       'launch',
                                       'gz_sim.launch.py'])]),
            launch_arguments=[('gz_args', [' -r -v 1 empty.sdf'])]),
        # 事件链：Gazebo 生成实体后 -> joint_state_broadcaster
        RegisterEventHandler(
            event_handler=OnProcessExit(
                target_action=gz_spawn_entity,
                on_exit=[joint_state_broadcaster_spawner],
            )
        ),
        # 事件链：joint_state_broadcaster -> gripper_controller
        RegisterEventHandler(
            event_handler=OnProcessExit(
                target_action=joint_state_broadcaster_spawner,
                on_exit=[gripper_controller_spawner],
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
