# 第12章：rosbag2教程

**目标:** 了解rosbag2的基本概念和简单使用方法

**教程级别:** 初级到中级

**时间:** 15分钟

## 什么是rosbag2？

rosbag2是ROS2中用于记录和回放数据的工具。它可以将ROS2系统中的话题数据保存到文件中，然后在需要时重新播放这些数据。

### 主要用途：
- **数据记录**：保存传感器数据、机器人状态等
- **数据回放**：重现历史数据进行分析或测试
- **离线处理**：在没有真实硬件的情况下处理数据
- **调试**：重现问题场景进行分析

## 基本概念

### 1. Bag文件
- 包含ROS2话题数据的文件
- 支持多种存储格式（如SQLite3、MCAP等）
- 包含时间戳和元数据信息

### 2. 录制（Recording）
- 将实时话题数据保存到bag文件
- 可以指定要录制的话题
- 支持压缩和过滤

### 3. 回放（Playback）
- 从bag文件读取数据并重新发布
- 可以控制播放速度
- 支持循环播放

## 命令行工具使用

### 1. 录制数据

#### 录制所有话题：
```bash
ros2 bag record -a
```

#### 录制指定话题：
```bash
ros2 bag record /turtle1/cmd_vel /turtle1/pose
```

#### 指定输出文件名：
```bash
ros2 bag record -o my_robot_data /turtle1/cmd_vel
```

### 2. 查看bag文件信息

#### 列出bag文件：
```bash
ros2 bag list
```

#### 查看bag文件详细信息：
```bash
ros2 bag info my_robot_data
```

### 3. 回放数据

#### 回放bag文件：
```bash
ros2 bag play my_robot_data
```

#### 控制播放速度：
```bash
ros2 bag play --rate 2.0 my_robot_data  # 2倍速播放
```

#### 循环播放：
```bash
ros2 bag play --loop my_robot_data
```

## 实际示例：小海龟数据录制

让我们通过一个完整的示例来学习rosbag2的使用：

### 步骤1：启动小海龟仿真器
```bash
ros2 run turtlesim turtlesim_node
```

### 步骤2：启动遥控节点
```bash
ros2 run turtlesim turtle_teleop_key
```

### 步骤3：录制小海龟数据
```bash
ros2 bag record -o turtle_demo /turtle1/cmd_vel /turtle1/pose
```

### 步骤4：控制小海龟移动
使用方向键控制小海龟移动，录制一些数据。

### 步骤5：停止录制
按 `Ctrl+C` 停止录制。

### 步骤6：查看录制结果
```bash
ros2 bag info turtle_demo
```

### 步骤7：回放数据
```bash
ros2 bag play turtle_demo
```

## 高级功能

### 1. 数据过滤
```bash
# 只录制特定时间范围的数据
ros2 bag record --start-time 2023-01-01T10:00:00 /turtle1/cmd_vel
```

### 2. 压缩录制
```bash
# 使用压缩减少文件大小
ros2 bag record --compression-mode file --compression-format zstd /turtle1/cmd_vel
```

### 3. 自定义存储格式
```bash
# 使用MCAP格式存储
ros2 bag record --storage mcap /turtle1/cmd_vel
```

## 常见问题解决

### 1. 录制权限问题
```bash
# 确保有写入权限
sudo chmod 755 /path/to/bag/directory
```

### 2. 磁盘空间不足
```bash
# 检查磁盘空间
df -h
# 使用压缩录制
ros2 bag record --compression-mode file /topic_name
```

### 3. 回放时话题不匹配
```bash
# 查看bag文件中的话题
ros2 bag info my_bag
# 确保回放时相关节点正在运行
```

## 最佳实践

### 1. 文件命名
- 使用有意义的文件名
- 包含日期和时间信息
- 例如：`robot_test_20231201_1430`

### 2. 数据组织
- 为不同测试创建不同文件夹
- 记录测试条件和环境信息
- 保存相关的配置文件

### 3. 存储管理
- 定期清理旧的bag文件
- 使用压缩减少存储空间
- 备份重要的数据文件

## 总结

rosbag2是ROS2中非常重要的数据管理工具，掌握其基本使用方法对于机器人开发和调试非常有帮助。通过本教程，您应该能够：

- 理解rosbag2的基本概念
- 使用命令行工具录制和回放数据
- 处理常见的录制和回放问题
- 应用最佳实践进行数据管理

在下一章的高级教程中，我们将学习如何使用编程接口来更灵活地处理bag文件数据。 