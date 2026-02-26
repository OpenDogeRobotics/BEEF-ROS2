# dds_demo（Python）

本包为《第8章：DDS与ROS2》教程的Python示例，涵盖：
- 性能测试发布/订阅
- QoS配置演示

## 依赖
- rclpy
- std_msgs

## 运行示例
### 1. 性能测试发布者
```bash
ros2 run dds_demo performance_publisher.py
```

### 2. 性能测试订阅者
```bash
ros2 run dds_demo performance_subscriber.py
```

### 3. QoS配置演示
```bash
ros2 run dds_demo qos_demo.py
```

更多用法和配置详见源码与教程。
