# TF2演示使用指南

## 快速开始

### 1. 编译包
```bash
cd ~/Desktop/BEEF-ROS
colcon build --packages-select tf2_demo
source install/setup.bash
```

### 2. 运行演示
```bash
ros2 launch tf2_demo tf2_demo.launch.py
```

### 3. 控制海龟
在另一个终端中运行：
```bash
ros2 run turtlesim turtle_teleop_key
```

## 演示内容

### 坐标系结构
```
world (世界坐标系)
├── turtle1 (海龟1坐标系)
│   └── carrot1 (固定偏移帧)
├── turtle2 (海龟2坐标系)
└── mystaticturtle (静态变换帧)
```

### 节点功能

1. **turtlesim_node**: 提供海龟仿真环境
2. **turtle1_tf2_broadcaster**: 发布turtle1的实时位置变换
3. **turtle2_tf2_broadcaster**: 发布turtle2的实时位置变换
4. **fixed_frame_broadcaster**: 在turtle1坐标系下创建carrot1固定帧
5. **tf2_listener**: 监听变换并控制turtle2跟随turtle1
6. **static_tf2_broadcaster**: 发布mystaticturtle静态变换
7. **rviz2**: 3D坐标系可视化

## 观察要点

### 在turtlesim中
- 两只海龟：turtle1（你控制的）和turtle2（自动跟随的）
- turtle2会自动跟随turtle1的移动

### 在RViz中
- 红色、绿色、蓝色箭头表示X、Y、Z轴
- 可以看到所有坐标系的实时位置和方向
- carrot1帧相对于turtle1有固定偏移
- mystaticturtle帧在world坐标系下有固定位置

## 调试工具

### 查看坐标系树
```bash
ros2 run tf2_tools view_frames
```
生成frames.pdf文件，显示坐标系关系图。

### 查看实时变换
```bash
ros2 run tf2_ros tf2_echo turtle1 turtle2
```
显示turtle2相对于turtle1的实时位置和方向。

### 查看静态变换
```bash
ros2 topic echo /tf_static
```
显示所有静态坐标系变换。

### 查看话题
```bash
ros2 topic list | grep tf
```
列出所有TF2相关话题。

## 学习目标

通过这个演示，你应该学会：

1. **TF2广播器**: 如何发布坐标系变换
2. **TF2监听器**: 如何查询坐标系变换
3. **坐标系树**: 理解多坐标系的层级关系
4. **静态vs动态变换**: 区别固定和变化的坐标系
5. **可视化**: 使用RViz进行3D坐标系可视化
6. **实际应用**: 多机器人系统中的坐标系管理

## 扩展实验

### 1. 修改carrot1的位置
编辑`fixed_frame_broadcaster.cpp`中的偏移值：
```cpp
t.transform.translation.x = 0.0;  // 修改X偏移
t.transform.translation.y = 2.0;  // 修改Y偏移
```

### 2. 添加新的静态变换
运行静态广播器时修改参数：
```bash
ros2 run tf2_demo static_tf2_broadcaster newframe 1 1 0 0 0 0
```

### 3. 观察时间戳
在RViz中可以看到每个坐标系都有时间戳，理解TF2的时间同步机制。

## 故障排除

### 常见问题
1. **RViz显示空白**: 检查Fixed Frame是否设置为"world"
2. **turtle2不跟随**: 检查tf2_listener节点是否正常运行
3. **坐标系不显示**: 确认所有广播器节点都在运行

### 调试命令
```bash
# 查看节点状态
ros2 node list
ros2 node info /tf2_listener

# 查看话题数据
ros2 topic echo /turtle1/pose
ros2 topic echo /turtle2/cmd_vel

# 查看服务
ros2 service list
``` 