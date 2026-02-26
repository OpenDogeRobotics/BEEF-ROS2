# ROS 2 测试、日志与监控入门简化教程

对于ROS 2初学者，我们聚焦工作中最常用的基础操作，去掉复杂配置和进阶功能，帮你快速掌握核心技能。


## 一、基础测试入门

### 1. 用colcon运行测试
`colcon`是ROS 2常用的编译和测试工具，核心命令就这两个：
```bash
# 运行所有包的测试
colcon test

# 只测试指定包（比如叫my_package）
colcon test --packages-select my_package
```


### 2. 查看测试结果
测试完必看结果，简单命令搞定：
```bash
# 看所有测试是否通过
colcon test-result --all

# 若有失败，看详细原因
colcon test-result --all --verbose
```


### 3. 用C++写简单测试（GTest）
假设你已有一个`ament_cmake`包，只需3步：

#### 步骤1：建测试文件
在包内新建`test/test_basic.cpp`：
```cpp
#include <gtest/gtest.h>

// 测试用例：测试1+1是否等于2
TEST(MyTestGroup, test_add) {
  EXPECT_EQ(1 + 1, 2); // 断言成功则测试通过
}

int main(int argc, char **argv) {
  testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}
```

#### 步骤2：改package.xml
添加测试依赖：
```xml
<test_depend>ament_cmake_gtest</test_depend>
```

#### 步骤3：改CMakeLists.txt
在`if(BUILD_TESTING)`块里加：
```cmake
if(BUILD_TESTING)
  find_package(ament_cmake_gtest REQUIRED)
  # 关联测试文件
  ament_add_gtest(my_test test/test_basic.cpp)
endif()
```


### 4. 用Python写简单测试（pytest）
已有`ament_python`包，两步搞定：

#### 步骤1：建测试文件
在包内新建`tests/test_basic.py`（文件名必须以`test_`开头）：
```python
# 测试2*3是否等于6
def test_multiply():
    assert 2 * 3 == 6
```

#### 步骤2：改setup.py
确保`setup()`里有测试依赖：
```python
setup(
    # ...其他配置
    tests_require=['pytest'],  # 加这行
)
```


### 5. 常用测试小技巧
- 只运行某个Python测试函数：
  ```bash
  colcon test --packages-select 你的包名 --pytest-args -k 函数名
  ```
- 实时看测试输出：
  ```bash
  colcon test --event-handlers console_cohesion+
  ```


## 二、简单测试ROS 2通信

### 1. 测试话题通信（Python示例）
验证节点能否正确收发消息：
```python
import rclpy
from rclpy.node import Node
from std_msgs.msg import String
import time

def test_topic_communication():
    rclpy.init()
    node = Node('test_node')
    
    # 存收到的消息
    received = []
    # 创建订阅者
    node.create_subscription(String, 'chat', lambda msg: received.append(msg.data), 10)
    # 创建发布者
    pub = node.create_publisher(String, 'chat', 10)
    
    # 发一条消息
    msg = String()
    msg.data = "hello"
    pub.publish(msg)
    
    # 等1秒收消息
    time.sleep(1)
    rclpy.spin_once(node, timeout_sec=1)
    
    # 检查是否收到
    assert len(received) > 0, "没收到消息"
    assert received[0] == "hello", "消息不对"
    
    node.destroy_node()
    rclpy.shutdown()
```


### 2. 测试服务通信（简单版）
验证服务能否正确响应：
```bash
# 先启动提供服务的节点（比如叫add_two_ints）
# 再用命令行调用测试
ros2 service call /add_two_ints example_interfaces/srv/AddTwoInts "{a: 2, b: 3}"
```
正常会返回`sum: 5`，说明服务工作正常。


## 三、日志记录基础

### 1. 查看实时日志
```bash
# 看所有节点的日志（类似打印信息）
ros2 topic echo /rosout

# 只看ERROR级别的日志
ros2 topic echo /rosout | grep "ERROR"

# 看指定节点的日志（比如my_node）
ros2 topic echo /rosout | grep "my_node"
```


### 2. 节点里写日志（代码示例）
#### C++节点：
```cpp
#include "rclcpp/rclcpp.hpp"

int main(int argc, char * argv[]) {
  rclcpp::init(argc, argv);
  auto node = rclcpp::Node::make_shared("my_node");
  
  // 不同级别日志
  RCLCPP_INFO(node->get_logger(), "这是普通信息");
  RCLCPP_WARN(node->get_logger(), "这是警告");
  RCLCPP_ERROR(node->get_logger(), "这是错误");
  
  rclcpp::shutdown();
  return 0;
}
```

#### Python节点：
```python
import rclpy
from rclpy.node import Node

def main(args=None):
    rclpy.init(args=args)
    node = Node("my_node")
    
    # 不同级别日志
    node.get_logger().info("这是普通信息")
    node.get_logger().warn("这是警告")
    node.get_logger().error("这是错误")
    
    node.destroy_node()
    rclpy.shutdown()

if __name__ == '__main__':
    main()
```


### 3. 调整日志级别
想让节点只输出重要日志（比如只看ERROR）：
```bash
# 临时设置（运行节点时生效）
ros2 run 你的包名 节点名 --ros-args --log-level ERROR
```


## 四、监控工具入门

### 1. 命令行监控常用工具
```bash
# 看话题发布频率（是否稳定）
ros2 topic hz /chat  # /chat是话题名

# 看话题占用带宽
ros2 topic bw /chat

# 检查系统状态（是否有错误）
ros2 doctor
```


### 2. 图形化工具rqt
```bash
# 启动rqt主界面（第一次可能需要安装：sudo apt install rqt）
rqt

# 常用插件：
# 1. 点上方"Plugins" -> "Topics" -> "Topic Monitor"：看话题详情
# 2. 点"Plugins" -> "Introspection" -> "Node Graph"：看节点关系图
# 3. 点"Plugins" -> "Logging" -> "Logger Level"：调整节点日志级别
```


### 3. 用ros2 bag记录和回放数据
```bash
# 记录指定话题（比如/chat和/cmd_vel）
ros2 bag record /chat /cmd_vel

# 回放记录的数据（会生成一个以时间命名的文件夹，比如2023-10-01-12-00-00）
ros2 bag play 2023-10-01-12-00-00
```


## 总结
初学者掌握这些就够了：
- 用`colcon test`跑测试，`colcon test-result`看结果
- 会写简单的C++（GTest）和Python（pytest）测试
- 用`ros2 topic echo /rosout`看日志，节点里用`INFO/WARN/ERROR`打日志
- 用`ros2 topic hz`监控话题，`rqt`看图形化界面
- 用`ros2 bag`记录回放数据

复杂的跟踪分析、自定义测试框架等，可以看完整版。