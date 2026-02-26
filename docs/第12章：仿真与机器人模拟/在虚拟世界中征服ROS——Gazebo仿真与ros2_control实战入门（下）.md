# 在虚拟世界中征服ROS：gz_ros2_control 完整指南

## 概述

> **重要提示**：
> - 本篇为进阶教程，**强烈建议先完成上篇学习**
> - 上篇涵盖：ros2_control基础概念、URDF配置、控制器原理、RRBot完整实战
> - 本篇专注：新一代gz_ros2_control的特有功能和高级应用

> **特别备注**:由于本章讲解官方代码，所以不作C++与Python的章节的分配！

### 新一代 gz_ros2_control 的核心优势

相比上篇介绍的传统gazebo_ros2_control，新一代方案具有显著优势：

| 对比项 | 传统方案 | gz_ros2_control |
|--------|----------|------------------|
| **性能** | 基础性能 | 优化的通信机制，更高效 |
| **稳定性** | 一般 | 改进的插件架构，更稳定 |
| **功能** | 基础功能 | 丰富的传感器和接口支持 |
| **兼容性** | 旧版Gazebo | 面向未来的Gazebo版本 |

### 与传统方案的区别

| 特性 | 传统gazebo_ros2_control | 新一代gz_ros2_control |
|------|------------------------|----------------------|
| Gazebo版本 | Classic (11.x) | Garden/Harmonic (新架构) |
| 性能 | 较低 | 显著提升 |
| 插件系统 | 有限 | 完全可扩展 |
| 传感器支持 | 基础 | 丰富的传感器生态 |
| 多机器人 | 复杂 | 原生支持 |

---

## 快速安装

> **环境要求**：请确保已按照上篇教程完成基础环境配置。

### 安装gz_ros2_control

```bash
# 安装核心包（替换{DISTRO}为您的ROS版本）
sudo apt install ros-{DISTRO}-gz-ros2-control \
                 ros-{DISTRO}-gz-ros2-control-demos

# 验证安装
ros2 pkg list | grep gz_ros2_control
```

### 版本兼容性

| ROS 版本 | Gazebo 版本 | 安装包名称 |
|---------|------------|------------|
| Humble | Fortress/Harmonic | `ros-humble-gz-ros2-control` |
| Jazzy | Harmonic | `ros-jazzy-gz-ros2-control` |
| Rolling | Ionic | `ros-rolling-gz-ros2-control` |

---

## 核心组件概览

`gz_ros2_control` 包含两个主要组件：

- **gz_ros2_control**：核心插件，提供Gazebo与ros2_control的桥接
- **gz_ros2_control_demos**：丰富的示例集合，包含配置文件、启动脚本和机器人模型

### 主要示例类型

| 示例类型 | 功能描述 | 适用场景 |
|---------|----------|----------|
| **Cart on Rail** | 导轨小车控制 | 学习基础关节控制 |
| **Mobile Robots** | 移动机器人控制 | 差分驱动、阿克曼转向等 |
| **Gripper** | 夹爪控制 | 模仿关节、力控制 |
| **Pendulum** | 摆锤系统 | 被动关节、复合控制 |



---

## gz_ros2_control 配置要点

> **基础知识**：ros2_control标签的基本概念请参考上篇教程。本节重点介绍gz_ros2_control的特有配置。

### 核心配置差异

与传统gazebo_ros2_control相比，gz_ros2_control的主要配置差异：

```xml
<ros2_control name="GazeboSimSystem" type="system">
  <hardware>
    <!-- 注意：插件名称不同 -->
    <plugin>gz_ros2_control/GazeboSimSystem</plugin>
    <param name="use_sim_time">true</param>
  </hardware>
  
  <joint name="slider_to_cart">
    <command_interface name="position"/>
    <state_interface name="position"/>
    <state_interface name="velocity"/>
  </joint>
</ros2_control>
```

### 关键配置参数

| 参数 | 说明 | 推荐值 |
|------|------|--------|
| `plugin` | 必须使用gz_ros2_control插件 | `gz_ros2_control/GazeboSimSystem` |
| `use_sim_time` | 使用仿真时间 | `true` |
| `robot_param` | 机器人描述参数名 | `robot_description` |

---

### 模仿关节配置要点

> **概念回顾**：模仿关节的基本概念请参考上篇教程。

#### gz_ros2_control 中的关键配置

```xml
<!-- 主关节：需要命令和状态接口 -->
<joint name="finger_joint">
  <command_interface name="position"/>
  <state_interface name="position"/>
  <state_interface name="velocity"/>
</joint>

<!-- 模仿关节：只需要状态接口 -->
<joint name="finger_joint_mimic">
  <state_interface name="position"/>
  <state_interface name="velocity"/>
  <!-- 重要：模仿关节不需要命令接口 -->
</joint>
```

**配置要点**：
- 主关节需要完整的命令和状态接口
- 模仿关节只配置状态接口
- URDF中的`<mimic>`标签会自动处理运动关系

---

### 传感器配置要点

#### 力/扭矩传感器

```xml
<sensor name="tcp_fts_sensor">
  <state_interface name="force.x"/>
  <state_interface name="force.y"/>
  <state_interface name="force.z"/>
  <state_interface name="torque.x"/>
  <state_interface name="torque.y"/>
  <state_interface name="torque.z"/>
</sensor>
```

#### IMU 传感器

```xml
<sensor name="imu_sensor">
  <state_interface name="orientation.x"/>
  <state_interface name="orientation.y"/>
  <state_interface name="orientation.z"/>
  <state_interface name="orientation.w"/>
  <state_interface name="angular_velocity.x"/>
  <state_interface name="angular_velocity.y"/>
  <state_interface name="angular_velocity.z"/>
  <state_interface name="linear_acceleration.x"/>
  <state_interface name="linear_acceleration.y"/>
  <state_interface name="linear_acceleration.z"/>
</sensor>
```

> **注意**：传感器的SDF配置和URDF引用方法请参考Gazebo官方文档。

---

## Gazebo 插件配置详解

除了 `ros2_control` 标签外，还需在 URDF 或 SDF 中添加 Gazebo 插件，用于解析 `ros2_control` 标签并加载相应的硬件接口和控制器管理器。

### 基础插件配置

#### URDF 中的插件配置

```xml
<gazebo>
  <plugin filename="gz_ros2_control-system" name="gz_ros2_control::GazeboSimROS2ControlPlugin">
    <!-- 控制器配置文件 -->
    <parameters>$(find gz_ros2_control_demos)/config/cart_controller_position.yaml</parameters>
    
    <!-- 可选：控制器管理器名称 -->
    <controller_manager_name>controller_manager</controller_manager_name>
    
    <!-- 可选：控制器管理器前缀 -->
    <controller_manager_prefix_node_name>controller_manager</controller_manager_prefix_node_name>
    
    <!-- 可选：机器人描述参数 -->
    <robot_param>robot_description</robot_param>
    <robot_param_node>robot_state_publisher</robot_param_node>
    
    <!-- 可选：仿真参数 -->
    <use_sim_time>true</use_sim_time>
  </plugin>
</gazebo>
```

#### SDF 中的插件配置

```xml
<plugin filename="gz_ros2_control-system" name="gz_ros2_control::GazeboSimROS2ControlPlugin">
  <parameters>$(find gz_ros2_control_demos)/config/cart_controller_position.yaml</parameters>
  <controller_manager_name>controller_manager</controller_manager_name>
</plugin>
```

### 插件参数详解

| 参数 | 描述 | 默认值 | 示例 |
|------|------|--------|------|
| `parameters` | 控制器配置文件路径 | 无 | `config/cart_controller.yaml` |
| `controller_manager_name` | 控制器管理器名称 | `controller_manager` | `my_controller_manager` |
| `robot_param` | 机器人描述参数名 | `robot_description` | `robot_description` |
| `robot_param_node` | 机器人状态发布节点 | `robot_state_publisher` | `robot_state_publisher` |
| `use_sim_time` | 使用仿真时间 | `true` | `true/false` |

### 多配置文件加载

可以加载多个配置文件来组织复杂的控制器设置：

```xml
<gazebo>
  <plugin filename="gz_ros2_control-system" name="gz_ros2_control::GazeboSimROS2ControlPlugin">
    <!-- 基础控制器配置 -->
    <parameters>$(find my_robot_control)/config/controller_manager.yaml</parameters>
    <!-- 关节控制器配置 -->
    <parameters>$(find my_robot_control)/config/joint_controllers.yaml</parameters>
    <!-- 传感器控制器配置 -->
    <parameters>$(find my_robot_control)/config/sensor_controllers.yaml</parameters>
  </plugin>
</gazebo>
```

`<plugin>` 标签还支持以下可选子元素：

- `<parameters>`：包含控制器配置的 YAML 文件，可多次使用以加载多个文件。
- `<controller_manager_name>`：设置控制器管理器名称（默认：`controller_manager`）

额外参数可通过子元素或 YAML 文件中的 ROS 参数设置：

```yaml
gz_ros_control:
  ros__parameters:
    hold_joints: false
    position_proportional_gain: 0.5
```

其他可设置参数：

- `<hold_joints>`：若为 `true`（默认），当接口未被声明时（例如控制器尚未激活），会保持关节位置。
- `<position_proportional_gain>`：设置比例增益（默认 `0.1`），决定位置控制关节的速度 `joint_velocity = joint_position_error * position_proportional_gain`。

> 💡 注：对于系统设计者，位置命令接口的行为相当于离散时间一阶系统，时间常数为 `T = 1 / (position_proportional_gain * controller_manager_update_rate)`。理论上，`position_proportional_gain` 不应超过 2（保证稳定性），更不应超过 1（避免振荡）。

---

### 命名空间与重映射

可通过添加 `<ros>` 节点将命名空间和重映射规则传递给控制器管理器及其加载的控制器。

#### URDF：

```xml
<ros>
  <namespace>my_namespace</namespace>
  <remapping>/robot_description:=/robot_description_full</remapping>
</ros>
```

#### SDF：

```xml
<ros>
  <namespace>my_namespace</namespace>
  <remapping>/robot_description:=/robot_description_full</remapping>
</ros>
```

---

## 默认 `gz_ros2_control` 行为

默认情况下（无自定义 `<plugin>`），`gz_ros2_control` 会直接从 URDF/SDF 中获取与 `ros2_control` 控制器通信所需的所有信息。这对大多数情况已足够，也适合初学者入门。

默认提供以下 `ros2_control` 接口：

- `hardware_interface::JointStateInterface`
- `hardware_interface::EffortJointInterface`
- `hardware_interface::VelocityJointInterface`

---

## 高级：自定义 `gz_ros2_control` 仿真插件

`gz_ros2_control` 的 Gazebo 插件还通过 `pluginlib` 提供接口，允许实现自定义 Gazebo 与 `ros2_control` 的交互插件，适用于模拟更复杂的机构（如非线性弹簧、连杆机构等）。

这些插件必须继承 `gz_ros2_control::GazeboSimSystemInterface`，其实现了一个模拟的 `hardware_interface::SystemInterface`，可直接读取和控制关节属性。

插件子类在 URDF/SDF 中指定，并在模型加载时动态加载。例如：

#### URDF：

```xml
<ros2_control name="MyCustomSystem" type="system">
  <hardware>
    <plugin>my_custom_plugin/MyCustomGazeboPlugin</plugin>
  </hardware>
  ...
</ros2_control>
```

#### SDF：

同理。

---

## 控制器配置详解

控制器配置是 `gz_ros2_control` 的核心部分，通过 YAML 文件定义控制器类型、参数和行为。

### 控制器管理器配置

```yaml
controller_manager:
  ros__parameters:
    # 控制器更新频率 (Hz)
    update_rate: 100
    
    # 控制器列表定义
    joint_state_broadcaster:
      type: joint_state_broadcaster/JointStateBroadcaster
    
    joint_trajectory_controller:
      type: joint_trajectory_controller/JointTrajectoryController
    
    # 可选：设置控制器启动顺序
    # 数字越小优先级越高
    joint_state_broadcaster:
      type: joint_state_broadcaster/JointStateBroadcaster
      spawner_args: ["--controller-manager", "/controller_manager"]
```

### 常用控制器类型详解

#### 1. 关节状态广播器（Joint State Broadcaster）

发布所有关节状态信息到 `/joint_states` 话题：

```yaml
joint_state_broadcaster:
  ros__parameters:
    # 可选：指定特定关节
    joints:
      - joint1
      - joint2
    # 可选：发布频率
    publish_rate: 50.0
    # 可选：使用仿真时间
    use_sim_time: true
```

#### 2. 关节轨迹控制器（Joint Trajectory Controller）

用于位置、速度或力矩控制：

```yaml
joint_trajectory_controller:
  ros__parameters:
    # 控制的关节列表
    joints:
      - slider_to_cart
    
    # 命令接口类型
    command_interfaces:
      - position  # 或 velocity, effort
    
    # 状态接口类型
    state_interfaces:
      - position
      - velocity
    
    # 动作服务器配置
    action_monitor_rate: 20.0
    
    # 允许的目标时间容差
    allow_partial_joints_goal: false
    
    # 约束配置
    constraints:
      stopped_velocity_tolerance: 0.01
      goal_time: 0.6
      slider_to_cart:
        trajectory: 0.05
        goal: 0.03
```

#### 3. 差分驱动控制器（Diff Drive Controller）

用于移动机器人的差分驱动控制：

```yaml
diff_drive_controller:
  ros__parameters:
    # 左右轮关节
    left_wheel_names: ["left_wheel_joint"]
    right_wheel_names: ["right_wheel_joint"]
    
    # 轮子参数
    wheel_separation: 0.4
    wheel_radius: 0.05
    
    # 命令和状态接口
    command_interfaces:
      - velocity
    state_interfaces:
      - position
      - velocity
    
    # 速度限制
    linear:
      x:
        has_velocity_limits: true
        max_velocity: 1.0
        min_velocity: -1.0
    angular:
      z:
        has_velocity_limits: true
        max_velocity: 1.0
        min_velocity: -1.0
    
    # 发布里程计
    publish_rate: 50.0
    odom_frame_id: odom
    base_frame_id: base_link
    pose_covariance_diagonal: [0.001, 0.001, 0.001, 0.001, 0.001, 0.01]
    twist_covariance_diagonal: [0.001, 0.001, 0.001, 0.001, 0.001, 0.01]
```

#### 4. 夹爪控制器（Gripper Action Controller）

用于夹爪的位置控制：

```yaml
gripper_action_controller:
  ros__parameters:
    joint: gripper_joint
    action_monitor_rate: 20.0
    goal_tolerance: 0.01
    max_effort: 100.0
    allow_stalling: false
    stall_velocity_threshold: 0.001
    stall_timeout: 1.0
```

### 完整配置示例

以下是一个完整的多控制器配置示例：

```yaml
controller_manager:
  ros__parameters:
    update_rate: 100
    use_sim_time: true
    
    # 控制器定义
    joint_state_broadcaster:
      type: joint_state_broadcaster/JointStateBroadcaster
    
    position_controller:
      type: joint_trajectory_controller/JointTrajectoryController
    
    velocity_controller:
      type: joint_trajectory_controller/JointTrajectoryController
    
    effort_controller:
      type: joint_trajectory_controller/JointTrajectoryController

# 位置控制器配置
position_controller:
  ros__parameters:
    joints:
      - slider_to_cart
    command_interfaces:
      - position
    state_interfaces:
      - position
      - velocity
    constraints:
      stopped_velocity_tolerance: 0.01
      goal_time: 0.6
      slider_to_cart:
        trajectory: 0.05
        goal: 0.03

# 速度控制器配置
velocity_controller:
  ros__parameters:
    joints:
      - slider_to_cart
    command_interfaces:
      - velocity
    state_interfaces:
      - position
      - velocity

# 力矩控制器配置
effort_controller:
  ros__parameters:
    joints:
      - slider_to_cart
    command_interfaces:
      - effort
    state_interfaces:
      - position
      - velocity
```

### 控制器参数调优指南

#### 轨迹控制器调优

| 参数 | 描述 | 推荐值 | 调优建议 |
|------|------|--------|----------|
| `goal_time` | 目标达到时间容差 | 0.5-2.0s | 根据系统响应速度调整 |
| `trajectory` | 轨迹跟踪容差 | 0.01-0.1 | 精度要求高时减小 |
| `goal` | 目标位置容差 | 0.01-0.05 | 根据机械精度设置 |
| `stopped_velocity_tolerance` | 停止速度容差 | 0.01-0.1 | 防止振荡 |

#### 差分驱动调优

| 参数 | 描述 | 调优建议 |
|------|------|----------|
| `wheel_separation` | 轮距 | 精确测量实际值 |
| `wheel_radius` | 轮子半径 | 考虑轮胎变形 |
| `max_velocity` | 最大速度 | 根据电机能力设置 |
| `pose_covariance_diagonal` | 位置协方差 | 根据传感器精度调整 |

---

## 故障排除与调试技巧

在使用 `gz_ros2_control` 过程中，可能会遇到各种问题。本节提供常见问题的解决方案和调试技巧。

### 常见问题及解决方案

#### 1. 控制器无法启动

**问题现象：**
```bash
[ERROR] [controller_manager]: Failed to load controller 'joint_trajectory_controller'
```

**可能原因及解决方案：**

| 原因 | 解决方案 |
|------|----------|
| 控制器类型错误 | 检查 YAML 配置中的 `type` 字段是否正确 |
| 关节名称不匹配 | 确保 YAML 中的关节名与 URDF 中一致 |
| 接口类型不支持 | 检查硬件接口是否支持所需的命令/状态接口 |
| 依赖包未安装 | 安装相应的控制器包，如 `ros-humble-joint-trajectory-controller` |

**调试命令：**
```bash
# 检查可用控制器类型
ros2 control list_controller_types

# 检查控制器状态
ros2 control list_controllers

# 查看控制器详细信息
ros2 control describe_controller <controller_name>
```

#### 2. 关节不响应命令

**问题现象：**
- 发送命令后关节不动
- 关节状态正常但无法控制

**调试步骤：**

1. **检查控制器状态**
```bash
ros2 control list_controllers
# 确保控制器状态为 'active'
```

2. **检查话题连接**
```bash
# 查看可用话题
ros2 topic list | grep trajectory

# 检查话题类型
ros2 topic info /joint_trajectory_controller/follow_joint_trajectory

# 监听关节状态
ros2 topic echo /joint_states
```

3. **手动发送测试命令**
```bash
# 发送简单轨迹命令
ros2 action send_goal /joint_trajectory_controller/follow_joint_trajectory control_msgs/action/FollowJointTrajectory "
{
  trajectory: {
    joint_names: ['slider_to_cart'],
    points: [
      {
        positions: [1.0],
        time_from_start: {sec: 2}
      }
    ]
  }
}"
```

#### 3. Gazebo 仿真不稳定

**问题现象：**
- 机器人模型抖动
- 关节运动不平滑
- 仿真速度过慢

**解决方案：**

1. **调整仿真参数**
```xml
<!-- 在 SDF 文件中添加物理引擎配置 -->
<physics name="1ms" type="ignored">
  <max_step_size>0.001</max_step_size>
  <real_time_factor>1.0</real_time_factor>
</physics>
```

2. **优化模型参数**
```xml
<!-- 增加关节阻尼 -->
<joint name="joint_name" type="revolute">
  <dynamics>
    <damping>0.1</damping>
    <friction>0.1</friction>
  </dynamics>
</joint>
```

3. **调整控制器参数**
```yaml
# 降低控制器更新频率
controller_manager:
  ros__parameters:
    update_rate: 50  # 从 100 降到 50
```

#### 4. 模仿关节不工作

**问题现象：**
- 从关节不跟随主关节运动
- 模仿关节运动方向错误

**检查清单：**

1. **URDF 配置检查**
```xml
<!-- 确保模仿关节配置正确 -->
<joint name="follower_joint" type="prismatic">
  <mimic joint="leader_joint" multiplier="1.0" offset="0.0"/>
</joint>
```

2. **ros2_control 配置检查**
```xml
<!-- 模仿关节不应有命令接口 -->
<joint name="follower_joint">
  <!-- 错误：不应有命令接口 -->
  <!-- <command_interface name="position"/> -->
  
  <!-- 正确：只有状态接口 -->
  <state_interface name="position"/>
  <state_interface name="velocity"/>
</joint>
```

### 调试工具和技巧

#### 1. 日志分析

**设置日志级别：**
```bash
# 设置详细日志
export RCUTILS_LOGGING_SEVERITY=DEBUG

# 或在启动文件中设置
ros2 launch gz_ros2_control_demos cart_example_position.launch.py --ros-args --log-level DEBUG
```

**查看特定节点日志：**
```bash
# 查看控制器管理器日志
ros2 node info /controller_manager

# 实时查看日志
ros2 run rqt_console rqt_console
```

#### 2. 可视化调试

**使用 RViz 可视化：**
```bash
# 启动 RViz
rviz2

# 添加以下显示项：
# - RobotModel: 显示机器人模型
# - TF: 显示坐标变换
# - JointState: 显示关节状态
```

**使用 rqt 工具：**
```bash
# 关节状态监控
rqt_joint_trajectory_controller

# 话题监控
rqt_topic

# 服务调用
rqt_service_caller
```

#### 3. 性能分析

**检查系统资源：**
```bash
# 查看 CPU 使用率
top -p $(pgrep -f gazebo)

# 查看内存使用
free -h

# 查看 ROS 2 节点性能
ros2 run ros2_introspection introspection_tool
```

**网络延迟检查：**
```bash
# 检查话题发布频率
ros2 topic hz /joint_states

# 检查话题延迟
ros2 topic delay /joint_states
```

### 最佳实践建议

#### 1. 开发流程

1. **分步测试**
   - 先测试单个关节
   - 再测试多关节协调
   - 最后测试完整系统

2. **配置验证**
   - 使用 `xacro` 检查 URDF 语法
   - 验证 YAML 配置文件格式
   - 检查关节名称一致性

3. **版本兼容性**
   - 确保 ROS 2 发行版兼容
   - 检查 Gazebo 版本匹配
   - 验证控制器包版本

#### 2. 性能优化

1. **仿真优化**
   - 合理设置物理引擎参数
   - 优化模型复杂度
   - 调整渲染质量

2. **控制器优化**
   - 选择合适的更新频率
   - 调整控制器参数
   - 避免不必要的计算

#### 3. 错误预防

1. **配置管理**
   - 使用版本控制管理配置文件
   - 建立配置文件模板
   - 定期备份工作配置

2. **测试策略**
   - 建立自动化测试
   - 定期回归测试
   - 文档化已知问题

---

## 示例演示：`gz_ros2_control_demos`

本软件包包含多个演示示例。可通过以下方式指定使用 URDF 或 SDF（默认为 URDF）：

```shell
ros2 launch gz_ros2_control_demos description_format:=sdf
```

---

### 小车在导轨上（Cart on Rail）

启动一个在 30 米导轨上的小车。

![Cart on Rail](img/gz_ros2_control.gif)

运行示例：

```shell
ros2 launch gz_ros2_control_demos cart_example_position.launch.py
ros2 launch gz_ros2_control_demos cart_example_velocity.launch.py
ros2 launch gz_ros2_control_demos cart_example_effort.launch.py
```

启动 Gazebo 后，运行以下命令控制小车：

```shell
ros2 run gz_ros2_control_demos example_position
ros2 run gz_ros2_control_demos example_velocity
ros2 run gz_ros2_control_demos example_effort
```

---

### 移动机器人（Mobile Robots）

![DiffBot](img/diff_drive.gif)

运行移动机器人示例：

```shell
ros2 launch gz_ros2_control_demos diff_drive_example.launch.py
ros2 launch gz_ros2_control_demos tricycle_drive_example.launch.py
ros2 launch gz_ros2_control_demos ackermann_drive_example.launch.py
ros2 launch gz_ros2_control_demos mecanum_drive_example.launch.py
```

运行控制命令：

```shell
ros2 run gz_ros2_control_demos example_mobile_robots
```

也可通过键盘控制：

```shell
ros2 run teleop_twist_keyboard teleop_twist_keyboard --ros-args -p stamped:=true
```

或手动发布 `/cmd_vel` 消息：

```shell
ros2 topic pub --rate 10 /cmd_vel geometry_msgs/msg/TwistStamped "{
  twist: {
    linear: { x: 0.7, y: 0.0, z: 0.0 },
    angular: { x: 0.0, y: 0.0, z: 1.0 }
  }
}"
```

---

### 夹爪（Gripper）

演示一个带模仿关节的平行夹爪：

```shell
ros2 launch gz_ros2_control_demos gripper_mimic_joint_example_position.launch.py
```

![Gripper](img/gz_gripper.gif)

若要演示在模仿关节使用 effort 接口时的初始位置和位置模仿行为，请运行：

```shell
ros2 launch gz_ros2_control_demos gripper_mimic_joint_example_effort.launch.py
```

发送示例命令：

```shell
ros2 run gz_ros2_control_demos example_gripper
```

---

### 带被动关节的摆锤（Pendulum with Passive Joints）

演示一个带摆臂的小车系统：

```shell
ros2 launch gz_ros2_control_demos pendulum_example_effort.launch.py
ros2 run gz_ros2_control_demos example_effort
```

使用 effort 接口控制小车在导轨上的自由度。

若想验证即使使用 position 接口，摆臂的物理行为也能正确模拟，请运行：

```shell
ros2 launch gz_ros2_control_demos pendulum_example_position.launch.py
ros2 run gz_ros2_control_demos example_position
```

---

## 关于命令接口的说明

`gz_ros2_control` 插件通过 `ros2_control` 的命令接口从控制器接收指令并施加到 Gazebo 仿真关节。支持三种命令接口，其行为如下：

| 接口类型 | 行为说明 |
|--------|---------|
| **Effort 命令接口** | 控制器请求的力或扭矩将直接施加到关节上。 |
| **Velocity 命令接口** | 请求的速度直接应用于关节。注意：在某些车辆模型中，使用 velocity 接口可能导致车轮打滑或里程计误差（因为车轮瞬时加速，而车体无法立即响应）。 |
| **Position 命令接口** | 插件控制关节速度以使其达到目标位置。计算方式为：<br>`joint_velocity = position_proportional_gain × joint_position_error × controller_manager_update_rate`。<br>这相当于一个离散一阶系统，时间常数 `T = 1 / (gain × update_rate)`。<br>增益 `position_proportional_gain` 一般不应 > 2（稳定性），最好 ≤ 1（避免振荡）。 |

> ✅ 最佳实践：对于高精度控制或系统响应分析，建议使用 effort 或 velocity 接口；position 接口适合快速原型但需谨慎调整增益。