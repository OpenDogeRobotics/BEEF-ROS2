# TF2演示包

这个包包含了第六章TF2与多坐标系实战的完整演示代码，展示了TF2的基本概念和实际应用。

## 功能特性

- **静态变换广播器**: 发布固定的坐标系变换
- **动态变换广播器**: 根据turtlesim海龟位置动态发布变换
- **固定帧广播器**: 在turtle1坐标系下创建固定的carrot1帧
- **TF2监听器**: 监听坐标系变换并控制turtle2跟随turtle1
- **RViz可视化**: 提供完整的3D坐标系可视化界面

## 编译和运行

### 1. 编译包
```bash
cd ~/Desktop/BEEF-ROS
colcon build --packages-select tf2_demo
source install/setup.bash
```

### 2. 运行完整演示
```bash
ros2 launch tf2_demo tf2_demo.launch.py
```

### 3. 控制海龟移动
在另一个终端中运行：
```bash
ros2 run turtlesim turtle_teleop_key
```

## 演示效果

运行后你将看到：
1. **turtlesim窗口**: 显示两只海龟
2. **RViz窗口**: 显示所有坐标系的可视化
3. **turtle2自动跟随**: turtle2会自动跟随你用键盘控制的turtle1
4. **坐标系树**: 包含world、turtle1、turtle2、carrot1、mystaticturtle等坐标系

## 坐标系结构

```
world
├── turtle1
│   └── carrot1 (固定偏移)
├── turtle2
└── mystaticturtle (静态变换)
```

## 调试工具

### 查看坐标系关系
```bash
ros2 run tf2_tools view_frames
```

### 查看实时变换
```bash
ros2 run tf2_ros tf2_echo turtle1 turtle2
```

### 查看静态变换
```bash
ros2 topic echo /tf_static
```

## 节点说明

### static_tf2_broadcaster
- 功能：发布静态坐标系变换
- 参数：child_frame_name x y z roll pitch yaw
- 示例：`ros2 run tf2_demo static_tf2_broadcaster mystaticturtle 0 0 1 0 0 0`

### dynamic_tf2_broadcaster
- 功能：根据turtlesim海龟位置动态发布变换
- 参数：turtlename (默认为"turtle")
- 订阅：/turtle*/pose话题

### fixed_frame_broadcaster
- 功能：在turtle1坐标系下创建固定的carrot1帧
- 偏移：相对于turtle1的(0, 2, 0)位置

### tf2_listener
- 功能：监听turtle1到turtle2的变换
- 控制：发布速度命令让turtle2跟随turtle1
- 服务：自动生成turtle2

## 学习要点

1. **TF2广播器**: 学习如何发布坐标系变换
2. **TF2监听器**: 学习如何查询坐标系变换
3. **坐标系树**: 理解多坐标系的层级关系
4. **时间同步**: 了解TF2的时间戳机制
5. **可视化**: 使用RViz进行3D坐标系可视化

## 故障排除

### 常见问题
1. **坐标系不存在**: 检查广播器是否正常运行
2. **变换查询失败**: 确认坐标系名称正确
3. **RViz显示异常**: 检查Fixed Frame设置

### 调试命令
```bash
# 查看所有话题
ros2 topic list

# 查看TF2相关话题
ros2 topic list | grep tf

# 查看节点状态
ros2 node list
ros2 node info /tf2_listener
``` 