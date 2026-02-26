# ROS 2 测试、日志与监控入门简化教程（Python版）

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


### 3. 用Python写简单测试（pytest）
假设你已有一个`ament_python`包，只需3步：

#### 步骤1：建测试文件
在包内新建`tests/test_basic.py`（文件名必须以`test_`开头）：
```python
import pytest

# 测试用例：测试1+1是否等于2
def test_add():
    assert 1 + 1 == 2

# 测试用例：测试字符串操作
def test_string():
    text = "hello world"
    assert "hello" in text
    assert len(text) == 11

# 测试用例：测试列表操作
def test_list():
    numbers = [1, 2, 3, 4, 5]
    assert len(numbers) == 5
    assert sum(numbers) == 15
    assert 3 in numbers
```


#### 步骤2：改setup.py
确保`setup()`里有测试依赖：
```python
from setuptools import setup

package_name = 'my_package'

setup(
    name=package_name,
    version='0.0.0',
    packages=[package_name],
    data_files=[
        ('share/ament_index/resource_index/packages',
            ['resource/' + package_name]),
        ('share/' + package_name, ['package.xml']),
    ],
    install_requires=['setuptools'],
    zip_safe=True,
    maintainer='your_name',
    maintainer_email='your_email@example.com',
    description='A simple ROS2 package',
    license='TODO: License declaration',
    tests_require=['pytest'],  # 添加测试依赖
    entry_points={
        'console_scripts': [
            'my_node = my_package.my_node:main',
        ],
    },
)
```


#### 步骤3：创建测试目录结构
确保你的包结构如下：
```
my_package/
├── my_package/
│   ├── __init__.py
│   └── my_node.py
├── tests/
│   ├── __init__.py
│   └── test_basic.py
├── resource/
│   └── my_package
├── package.xml
└── setup.py
```


### 4. 常用测试小技巧
- 只运行某个Python测试函数：
  ```bash
  colcon test --packages-select 你的包名 --pytest-args -k 函数名
  ```
- 实时看测试输出：
  ```bash
  colcon test --event-handlers console_cohesion+
  ```
- 运行特定测试文件：
  ```bash
  colcon test --packages-select 你的包名 --pytest-args tests/test_basic.py
  ```


## 二、简单测试ROS 2通信

### 1. 测试话题通信
验证节点能否正确收发消息：
```python
import rclpy
from rclpy.node import Node
from std_msgs.msg import String
import time
import pytest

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

# 更完整的测试类示例
class TestTopicCommunication:
    def setup_method(self):
        rclpy.init()
        self.node = Node('test_node')
        self.received_messages = []
        
    def teardown_method(self):
        self.node.destroy_node()
        rclpy.shutdown()
        
    def test_string_topic(self):
        # 创建订阅者
        self.node.create_subscription(
            String, 
            'test_topic', 
            lambda msg: self.received_messages.append(msg.data), 
            10
        )
        
        # 创建发布者
        pub = self.node.create_publisher(String, 'test_topic', 10)
        
        # 发送测试消息
        test_msg = String()
        test_msg.data = "test message"
        pub.publish(test_msg)
        
        # 等待消息接收
        time.sleep(0.5)
        rclpy.spin_once(self.node, timeout_sec=0.5)
        
        # 验证结果
        assert len(self.received_messages) > 0
        assert self.received_messages[0] == "test message"
```


### 2. 测试服务通信
验证服务能否正确响应：
```python
import rclpy
from rclpy.node import Node
from example_interfaces.srv import AddTwoInts
import time

class TestServiceCommunication:
    def setup_method(self):
        rclpy.init()
        self.node = Node('test_service_node')
        
    def teardown_method(self):
        self.node.destroy_node()
        rclpy.shutdown()
        
    def test_add_two_ints_service(self):
        # 创建服务
        service = self.node.create_service(
            AddTwoInts, 
            'add_two_ints', 
            self.add_two_ints_callback
        )
        
        # 创建客户端
        client = self.node.create_client(AddTwoInts, 'add_two_ints')
        
        # 等待服务可用
        while not client.wait_for_service(timeout_sec=1.0):
            self.node.get_logger().info('服务不可用，等待中...')
        
        # 发送请求
        request = AddTwoInts.Request()
        request.a = 5
        request.b = 3
        
        future = client.call_async(request)
        rclpy.spin_until_future_complete(self.node, future)
        
        # 验证结果
        response = future.result()
        assert response.sum == 8
        
    def add_two_ints_callback(self, request, response):
        response.sum = request.a + request.b
        return response
```


### 3. 测试动作通信
```python
import rclpy
from rclpy.node import Node
from rclpy.action import ActionClient
from example_interfaces.action import Fibonacci
import time

class TestActionCommunication:
    def setup_method(self):
        rclpy.init()
        self.node = Node('test_action_node')
        
    def teardown_method(self):
        self.node.destroy_node()
        rclpy.shutdown()
        
    def test_fibonacci_action(self):
        # 创建动作客户端
        client = ActionClient(self.node, Fibonacci, 'fibonacci')
        
        # 等待动作服务器可用
        while not client.wait_for_server(timeout_sec=1.0):
            self.node.get_logger().info('动作服务器不可用，等待中...')
        
        # 发送目标
        goal_msg = Fibonacci.Goal()
        goal_msg.order = 5
        
        future = client.send_goal_async(goal_msg)
        rclpy.spin_until_future_complete(self.node, future)
        
        goal_handle = future.result()
        
        # 获取结果
        future = goal_handle.get_result_async()
        rclpy.spin_until_future_complete(self.node, future)
        
        result = future.result().result
        # 验证斐波那契数列前5项
        expected = [0, 1, 1, 2, 3]
        assert result.sequence == expected
```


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


### 2. 节点里写日志（Python示例）
```python
import rclpy
from rclpy.node import Node

def main(args=None):
    rclpy.init(args=args)
    node = Node("my_node")
    
    # 不同级别日志
    node.get_logger().debug("这是调试信息")
    node.get_logger().info("这是普通信息")
    node.get_logger().warn("这是警告")
    node.get_logger().error("这是错误")
    node.get_logger().fatal("这是致命错误")
    
    # 带参数的日志
    count = 5
    node.get_logger().info(f"处理了 {count} 个消息")
    
    # 格式化日志
    node.get_logger().info("用户 %s 登录了系统", "张三")
    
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

# 设置特定节点的日志级别
ros2 run 你的包名 节点名 --ros-args --log-level my_node:=ERROR

# 设置所有节点的日志级别
ros2 run 你的包名 节点名 --ros-args --log-level *:=ERROR
```


### 4. 在测试中使用日志
```python
import rclpy
from rclpy.node import Node
import pytest

class TestWithLogging:
    def setup_method(self):
        rclpy.init()
        self.node = Node('test_node')
        
    def teardown_method(self):
        self.node.destroy_node()
        rclpy.shutdown()
        
    def test_with_logging(self):
        # 记录测试开始
        self.node.get_logger().info("开始测试话题通信")
        
        # 执行测试逻辑
        result = self.perform_test()
        
        # 记录测试结果
        if result:
            self.node.get_logger().info("测试通过")
        else:
            self.node.get_logger().error("测试失败")
            
        assert result
        
    def perform_test(self):
        # 模拟测试逻辑
        return True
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

# 查看话题列表
ros2 topic list

# 查看话题信息
ros2 topic info /chat

# 查看话题类型
ros2 topic type /chat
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

# 查看bag文件信息
ros2 bag info 2023-10-01-12-00-00
```


### 4. Python监控脚本示例
```python
import rclpy
from rclpy.node import Node
from rclpy.qos import QoSProfile, ReliabilityPolicy
import time

class SystemMonitor(Node):
    def __init__(self):
        super().__init__('system_monitor')
        
        # 设置QoS
        qos = QoSProfile(
            reliability=ReliabilityPolicy.BEST_EFFORT,
            depth=10
        )
        
        # 订阅系统状态话题
        self.subscription = self.create_subscription(
            String,
            '/system_status',
            self.status_callback,
            qos
        )
        
        # 创建定时器，每秒检查一次
        self.timer = self.create_timer(1.0, self.check_system)
        
        self.status_count = 0
        self.last_status_time = time.time()
        
    def status_callback(self, msg):
        self.status_count += 1
        self.last_status_time = time.time()
        self.get_logger().info(f'收到状态消息: {msg.data}')
        
    def check_system(self):
        current_time = time.time()
        time_since_last = current_time - self.last_status_time
        
        # 检查系统是否正常
        if time_since_last > 5.0:  # 5秒没收到消息
            self.get_logger().warn('系统可能异常，超过5秒未收到状态消息')
        else:
            self.get_logger().info(f'系统正常，状态消息计数: {self.status_count}')

def main(args=None):
    rclpy.init(args=args)
    monitor = SystemMonitor()
    
    try:
        rclpy.spin(monitor)
    except KeyboardInterrupt:
        pass
    finally:
        monitor.destroy_node()
        rclpy.shutdown()

if __name__ == '__main__':
    main()
```


## 五、高级测试技巧

### 1. 参数化测试
```python
import pytest

@pytest.mark.parametrize("input,expected", [
    (1, 2),
    (2, 4),
    (3, 6),
    (4, 8),
])
def test_multiply_by_two(input, expected):
    assert input * 2 == expected

@pytest.mark.parametrize("a,b,expected", [
    (1, 1, 2),
    (2, 3, 5),
    (-1, 1, 0),
    (0, 0, 0),
])
def test_add_integers(a, b, expected):
    assert a + b == expected
```


### 2. 测试夹具（Fixtures）
```python
import pytest
import rclpy
from rclpy.node import Node

@pytest.fixture
def ros_node():
    """创建ROS节点的夹具"""
    rclpy.init()
    node = Node('test_node')
    yield node
    node.destroy_node()
    rclpy.shutdown()

@pytest.fixture
def test_data():
    """提供测试数据的夹具"""
    return {
        'numbers': [1, 2, 3, 4, 5],
        'strings': ['hello', 'world'],
        'dict': {'key': 'value'}
    }

def test_with_fixtures(ros_node, test_data):
    # 使用夹具提供的节点和数据
    ros_node.get_logger().info("使用夹具进行测试")
    assert len(test_data['numbers']) == 5
    assert 'hello' in test_data['strings']
```


### 3. 异步测试
```python
import asyncio
import pytest

@pytest.mark.asyncio
async def test_async_operation():
    # 模拟异步操作
    await asyncio.sleep(0.1)
    result = await some_async_function()
    assert result == "expected"

async def some_async_function():
    await asyncio.sleep(0.05)
    return "expected"
```


## 总结
初学者掌握这些就够了：
- 用`colcon test`跑测试，`colcon test-result`看结果
- 会写简单的Python（pytest）测试，包括参数化测试和夹具
- 用`ros2 topic echo /rosout`看日志，节点里用`INFO/WARN/ERROR`打日志
- 用`ros2 topic hz`监控话题，`rqt`看图形化界面
- 用`ros2 bag`记录回放数据
- 会写ROS 2通信的测试（话题、服务、动作）

复杂的跟踪分析、自定义测试框架等，可以看完整版。