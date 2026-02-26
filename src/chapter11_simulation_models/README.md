# Gazebo机器人仿真项目

这是一个基于ROS2和Gazebo的机器人仿真项目，包含完整的差速驱动机器人模型、传感器仿真和避障算法。

## 项目结构

```
gazebo_robot_sim/
├── CMakeLists.txt              # 构建配置文件
├── package.xml                 # 包配置文件
├── launch/
│   └── gazebo_launch.py        # 仿真启动文件
├── worlds/
│   └── empty_world.world       # Gazebo世界文件
├── urdf/
│   └── my_robot.urdf.xacro     # 机器人URDF模型
├── config/
│   ├── diff_drive_controller.yaml  # 差速驱动控制器配置
│   └── robot_view.rviz         # RViz配置文件
├── models/
│   └── my_robot/
│       ├── model.sdf           # Gazebo模型文件
│       └── model.config        # 模型配置文件
├── scripts/
│   ├── robot_controller.py     # 机器人控制器节点
│   └── obstacle_avoider.py     # 避障算法节点
└── resource/
    └── gazebo_robot_sim        # 资源文件
```

## 功能特性

### 机器人模型
- **差速驱动**：双轮差速驱动机器人
- **传感器**：激光雷达和相机
- **物理特性**：完整的质量和惯性参数

### 仿真环境
- **障碍物**：多个彩色障碍物用于测试避障
- **物理引擎**：优化的ODE物理引擎配置
- **光照**：真实的光照和阴影效果

### 控制算法
- **基础控制**：简单的直线运动和转向
- **避障算法**：基于状态机的智能避障
- **传感器融合**：激光雷达数据处理

## 安装依赖

### 系统要求
- Ubuntu 20.04/22.04
- ROS2 Humble/Foxy
- Gazebo Garden

### 安装步骤

1. **安装Gazebo**
```bash
sudo apt update
sudo apt install gz-garden
```

2. **安装ROS2-Gazebo桥接**
```bash
sudo apt install ros-humble-gazebo-ros-pkgs
```

3. **安装其他依赖**
```bash
sudo apt install python3-numpy
```

## 使用方法

### 1. 编译项目
```bash
cd ~/ros2_ws
colcon build --packages-select gazebo_robot_sim
source install/setup.bash
```

### 2. 启动仿真
```bash
ros2 launch gazebo_robot_sim gazebo_launch.py
```

### 3. 手动控制（可选）
```bash
# 新终端
ros2 run teleop_twist_keyboard teleop_twist_keyboard
```

### 4. 查看话题
```bash
# 查看所有话题
ros2 topic list

# 查看激光雷达数据
ros2 topic echo /scan

# 查看里程计数据
ros2 topic echo /diff_drive_controller/odom
```

## 配置说明

### 机器人参数
- **轮距**：0.24米
- **轮半径**：0.05米
- **最大速度**：1.0 m/s
- **最大角速度**：2.0 rad/s

### 避障参数
- **安全距离**：0.5米
- **障碍物阈值**：0.3米
- **基础速度**：0.3 m/s
- **转向速度**：0.5 rad/s

### 传感器参数
- **激光雷达**：720个采样点，±90度扫描范围
- **相机**：800x600分辨率，30fps

## 自定义配置

### 修改机器人参数
编辑 `config/diff_drive_controller.yaml` 文件：
```yaml
diff_drive_controller:
  wheel_separation: 0.24  # 修改轮距
  wheel_radius: 0.05      # 修改轮半径
  maxWheelTorque: 20      # 修改最大扭矩
```

### 修改避障参数
编辑 `scripts/obstacle_avoider.py` 文件：
```python
self.safety_distance = 0.5    # 安全距离
self.obstacle_threshold = 0.3  # 障碍物阈值
self.base_speed = 0.3         # 基础速度
```

### 添加新障碍物
编辑 `worlds/empty_world.world` 文件，添加新的模型：
```xml
<model name="new_obstacle">
  <static>true</static>
  <link name="link">
    <collision name="collision">
      <geometry>
        <box>
          <size>0.5 0.5 1.0</size>
        </box>
      </geometry>
    </collision>
    <visual name="visual">
      <geometry>
        <box>
          <size>0.5 0.5 1.0</size>
        </box>
      </geometry>
      <material>
        <ambient>1 1 0 1</ambient>
        <diffuse>1 1 0 1</diffuse>
      </material>
    </visual>
  </link>
  <pose>3 2 0.5 0 0 0</pose>
</model>
```

## 故障排除

### 常见问题

1. **Gazebo无法启动**
   - 检查Gazebo安装：`gz sim --version`
   - 确保环境变量正确：`echo $GAZEBO_MODEL_PATH`

2. **机器人不移动**
   - 检查控制器状态：`ros2 control list_controllers`
   - 检查话题连接：`ros2 topic list`

3. **传感器数据异常**
   - 检查URDF文件中的传感器配置
   - 验证话题名称匹配

4. **性能问题**
   - 降低仿真精度：修改world文件中的物理引擎参数
   - 关闭不必要的可视化：在launch文件中设置`gui=False`

### 调试技巧

1. **使用RViz调试**
```bash
ros2 run rviz2 rviz2
```

2. **查看TF变换**
```bash
ros2 run tf2_tools view_frames
```

3. **录制和回放数据**
```bash
# 录制
ros2 bag record /scan /odom /cmd_vel

# 回放
ros2 bag play my_bag
```

## 扩展功能

### 添加新传感器
1. 在URDF文件中添加传感器链接和关节
2. 配置Gazebo传感器插件
3. 创建相应的ROS2节点处理数据

### 实现导航功能
1. 集成SLAM算法（如gmapping）
2. 添加路径规划器（如nav2）
3. 实现目标点导航

### 多机器人仿真
1. 复制机器人模型
2. 修改命名空间
3. 调整启动文件

## 许可证

本项目采用Apache License 2.0许可证。

## 贡献

欢迎提交Issue和Pull Request来改进这个项目。 