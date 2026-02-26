# Copyright 2022 Open Source Robotics Foundation, Inc.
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
from launch.actions import DeclareLaunchArgument, IncludeLaunchDescription, OpaqueFunction
from launch.actions import RegisterEventHandler
from launch.event_handlers import OnProcessExit
from launch.launch_description_sources import PythonLaunchDescriptionSource
from launch.substitutions import Command, FindExecutable, LaunchConfiguration, PathJoinSubstitution

from launch_ros.actions import Node
from launch_ros.substitutions import FindPackageShare


"""
文件: diff_drive_example.launch.py
简介: 差速驱动（diff drive）示例。通过 xacro 生成机器人描述，Gazebo 生成实体，按序加载关节状态广播器与差速驱动控制器，并桥接 /clock。
"""
def generate_launch_description():
    # 启动参数
    use_sim_time = LaunchConfiguration('use_sim_time', default=True)  # 是否使用仿真时钟

    def robot_state_publisher(context):
        """运行时根据传入的 description_format（urdf/sdf）生成 robot_description 并启动 RSP。"""
        performed_description_format = LaunchConfiguration('description_format').perform(context)  # 解析描述格式
        # 通过 xacro 获取 URDF 或 SDF
        robot_description_content = Command(
            [
                PathJoinSubstitution([FindExecutable(name='xacro')]),
                ' ',
                PathJoinSubstitution([
                    FindPackageShare('gz_ros2_control_demos'),
                    performed_description_format,
                    f'test_diff_drive.xacro.{performed_description_format}'
                ]),
            ]
        )
        robot_description = {'robot_description': robot_description_content}
        node_robot_state_publisher = Node(
            package='robot_state_publisher',
            executable='robot_state_publisher',
            output='screen',
            parameters=[robot_description]
        )
        return [node_robot_state_publisher]

    # 控制器参数（差速驱动）
    robot_controllers = PathJoinSubstitution(
        [
            FindPackageShare('gz_ros2_control_demos'),
            'config',
            'diff_drive_controller.yaml',
        ]
    )

    # Gazebo 中根据 /robot_description 生成实体
    gz_spawn_entity = Node(
        package='ros_gz_sim',
        executable='create',
        output='screen',
        arguments=['-topic', 'robot_description', '-name',
                   'diff_drive', '-allow_renaming', 'true'],
    )

    # 控制器 spawner：先 JSB，再 diff_drive_base_controller
    joint_state_broadcaster_spawner = Node(
        package='controller_manager',
        executable='spawner',
        arguments=['joint_state_broadcaster'],
    )
    diff_drive_base_controller_spawner = Node(
        package='controller_manager',
        executable='spawner',
        arguments=[
            'diff_drive_base_controller',
            '--param-file',
            robot_controllers,
            '--controller-ros-args',
            '-r /diff_drive_controller/cmd_vel:=/cmd_vel',  # 重映射控制器指令话题为标准 /cmd_vel
        ],
    )

    # 桥接 /clock
    bridge = Node(
        package='ros_gz_bridge',
        executable='parameter_bridge',
        arguments=['/clock@rosgraph_msgs/msg/Clock[gz.msgs.Clock'],
        output='screen'
    )

    ld = LaunchDescription([
        # 启动 Gazebo 空世界并自动运行
        IncludeLaunchDescription(
            PythonLaunchDescriptionSource(
                [PathJoinSubstitution([FindPackageShare('ros_gz_sim'),
                                       'launch',
                                       'gz_sim.launch.py'])]),
            launch_arguments=[('gz_args', [' -r -v 1 empty.sdf'])]),
        # 事件链：实体创建 -> JSB -> diff drive 控制器
        RegisterEventHandler(
            event_handler=OnProcessExit(
                target_action=gz_spawn_entity,
                on_exit=[joint_state_broadcaster_spawner],
            )
        ),
        RegisterEventHandler(
            event_handler=OnProcessExit(
                target_action=joint_state_broadcaster_spawner,
                on_exit=[diff_drive_base_controller_spawner],
            )
        ),
        bridge,
        gz_spawn_entity,
        # 启动参数
        DeclareLaunchArgument(
            'use_sim_time',
            default_value=use_sim_time,
            description='如果为真，使用仿真时钟'),
        DeclareLaunchArgument(
            'description_format',
            default_value='urdf',
            description='机器人描述格式（urdf 或 sdf）'),
    ])
    # 运行时注入 RSP
    ld.add_action(OpaqueFunction(function=robot_state_publisher))
    return ld
