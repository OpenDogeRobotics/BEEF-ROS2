# Event Handling Demo Package

这是一个ROS2事件处理与Launch文件演示包，展示了第5章中介绍的各种事件处理机制和Launch文件的使用方法。

## 功能特性

### 1. 事件处理演示
- **消息回调**：订阅话题并处理接收到的消息
- **服务回调**：提供加法服务，处理服务请求
- **定时器回调**：周期性发布消息
- **参数回调**：动态响应参数变化
- **守护条件**：模拟复杂事件触发

### 2. 条件启动机制
- 根据参数决定是否启用特定功能
- 支持动态参数配置
- 条件化节点启动

### 3. Launch文件功能
- 参数化启动配置
- 条件启动节点
- 延迟启动机制
- C++/Python版本选择

## 节点说明

### 1. event_demo_node
综合事件处理演示节点，包含：
- 订阅 `/chatter` 话题
- 发布 `/chatter` 和 `/cmd_vel` 话题
- 提供 `/add_two_ints` 服务
- 定时器周期性发布消息
- 参数动态配置

**参数：**
- `enable_timer` (bool): 是否启用定时器，默认true
- `timer_period` (double): 定时器周期（秒），默认1.0
- `enable_service` (bool): 是否启用服务，默认true

### 2. timer_publisher
定时器发布者节点，周期性发布消息。

**参数：**
- `publish_frequency` (double): 发布频率（Hz），默认2.0
- `message_prefix` (string): 消息前缀，默认"Hello from timer"

### 3. service_server
服务服务器节点，提供加法服务。

**参数：**
- `service_name` (string): 服务名称，默认"add_two_ints"
- `enable_logging` (bool): 是否启用日志，默认true

### 4. service_client
服务客户端节点，定期调用服务。

**参数：**
- `service_name` (string): 服务名称，默认"add_two_ints"
- `call_frequency` (double): 调用频率（Hz），默认1.0
- `a_value` (int): 参数a的值，默认10
- `b_value` (int): 参数b的值，默认20

## 编译和运行

### 1. 编译
```bash
# 在工作空间根目录
colcon build --packages-select event_handling_demo
source install/setup.bash
```

### 2. 运行单个节点

#### C++版本
```bash
# 事件处理演示节点
ros2 run event_handling_demo event_demo_node

# 定时器发布者
ros2 run event_handling_demo timer_publisher

# 服务服务器
ros2 run event_handling_demo service_server

# 服务客户端
ros2 run event_handling_demo service_client
```

#### Python版本
```bash
# 事件处理演示节点
ros2 run event_handling_demo event_demo_node.py

# 定时器发布者
ros2 run event_handling_demo timer_publisher.py

# 服务服务器
ros2 run event_handling_demo service_server.py

# 服务客户端
ros2 run event_handling_demo service_client.py
```

### 3. 使用Launch文件

#### 基础演示
```bash
# 启动事件处理演示节点
ros2 launch event_handling_demo event_demo_launch.py

# 自定义参数
ros2 launch event_handling_demo event_demo_launch.py enable_timer:=false timer_period:=2.0 use_cpp:=false
```

#### 完整演示
```bash
# 启动所有节点
ros2 launch event_handling_demo full_demo_launch.py

# 自定义配置
ros2 launch event_handling_demo full_demo_launch.py use_cpp:=false enable_service_client:=false
```

## 测试方法

### 1. 测试消息发布
```bash
# 发布测试消息
ros2 topic pub /chatter std_msgs/msg/String "data: '前进'"
ros2 topic pub /chatter std_msgs/msg/String "data: '停止'"
```

### 2. 测试服务调用
```bash
# 手动调用服务
ros2 service call /add_two_ints example_interfaces/srv/AddTwoInts "{a: 5, b: 3}"
```

### 3. 测试参数设置
```bash
# 设置参数
ros2 param set /event_demo_node timer_period 0.5
ros2 param set /event_demo_node enable_timer false
```

### 4. 监控话题
```bash
# 查看话题列表
ros2 topic list

# 监听话题
ros2 topic echo /chatter
ros2 topic echo /cmd_vel
ros2 topic echo /timer_topic
```

## 学习要点

1. **事件处理机制**：理解ROS2中各种事件回调的使用方法
2. **条件启动**：掌握基于参数的条件启动机制
3. **Launch文件**：学习Launch文件的编写和参数化配置
4. **参数管理**：了解动态参数设置和回调机制
5. **多语言支持**：对比C++和Python实现的差异

## 扩展练习

1. 添加新的消息类型处理
2. 实现更复杂的条件启动逻辑
3. 创建自定义的Launch文件组合
4. 添加动作（Action）支持
5. 实现节点生命周期管理

## 故障排除

1. **编译错误**：确保已安装所有依赖包
2. **运行错误**：检查ROS2环境是否正确设置
3. **参数错误**：验证参数名称和类型是否正确
4. **服务调用失败**：确保服务服务器已启动

## 相关文档

- [ROS2 Launch文件官方文档](https://docs.ros.org/en/humble/Tutorials/Launch-Files/Creating-Launch-Files.html)
- [ROS2参数官方文档](https://docs.ros.org/en/humble/Tutorials/Parameters/Understanding-ROS2-Parameters.html)
- [ROS2事件处理官方文档](https://docs.ros.org/en/humble/Tutorials/Topics/Understanding-ROS2-Topics.html) 