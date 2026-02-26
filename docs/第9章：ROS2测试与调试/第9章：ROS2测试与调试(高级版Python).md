# ROS 2 测试、跟踪、日志与监控全解析（Python版）

## 一、基础测试入门

### 1. 构建并运行您的测试

ROS 2 推荐使用 `colcon` 工具来编译和运行测试，它能统一管理不同类型的包和测试框架。

- **基本命令**：在工作空间根目录下执行以下命令，即可运行所有包的测试
  ```bash
  colcon test --ctest-args tests [package_selection_args]
  ```
  其中 `[package_selection_args]` 是可选参数，用于指定只测试某些包。

- **指定测试包**：如果只想测试某个特定的包，可以使用 `--packages-select` 参数
  ```bash
  colcon test --packages-select my_package
  ```

> **重要提示**：在运行测试前，无需手动 `source` 工作空间。`colcon test` 会自动确保测试在正确的环境下运行，并能访问所有依赖项，这大大简化了测试流程。

### 2. 检查测试结果

测试完成后，需要查看测试结果以了解测试是否通过，以及失败的原因。

- **查看所有测试结果**：使用以下命令可以查看所有测试的总体结果
  ```bash
  colcon test-result --all
  ```

- **查看失败详情**：如果有测试失败，想要查看具体的失败信息，可以加上 `--verbose` 标志
  ```bash
  colcon test-result --all --verbose
  ```
  该命令会显示失败的测试用例名称、失败原因等详细信息，帮助定位问题。

### 3. 使用 Python 调试工具

当测试出现问题时，Python 提供了多种调试工具：

- **pdb**：Python 内置调试器
- **ipdb**：增强版的 pdb，提供更好的交互体验
- **pytest**：强大的测试框架，内置调试功能

### 4. 使用 pytest 编写基本测试

对于 Python 包，ROS 2 通常使用 `pytest` 作为测试框架。假设您已经有一个基本的 `ament_python` 包，下面是添加 Python 测试的步骤：

#### 步骤 1：修改 setup.py
确保 `setup()` 函数调用中包含 `tests_require` 参数，指定测试依赖 `pytest`：
```python
tests_require=['pytest'],
```

#### 步骤 2：创建 tests 目录
在包根目录下新建 `tests/` 文件夹，所有测试文件需以 `test_*.py` 命名，这样 `pytest` 才能自动发现它们。例如一个典型的包结构如下：
```
awesome_ros_package/
  awesome_ros_package/
      __init__.py
      fozzie.py
  package.xml
  setup.cfg
  setup.py
  tests/
      test_init.py
      test_copyright.py
      test_fozzie.py
```

#### 步骤 3：编写测试内容
在测试文件中编写测试函数，例如 `test_math.py`：
```python
def test_math():
    # 断言 2 + 2 等于 4
    assert 2 + 2 == 4

def test_string_operations():
    # 测试字符串操作
    text = "Hello, ROS 2!"
    assert len(text) == 13
    assert "ROS" in text
```

### 5. 运行测试和特殊命令

Python 包的测试运行和结果查看方法与 C++ 包类似，依然使用 `colcon test` 和 `colcon test-result` 命令。此外，还有一些特殊命令可以满足不同的测试需求：

- **传递参数给 pytest**：可以通过 `--pytest-args` 给 `pytest` 传递参数，例如只运行指定函数：
  ```bash
  colcon test --packages-select <包名> --pytest-args -k name_of_the_test_function
  ```
  其中 `-k` 选项用于匹配测试函数名。

- **实时查看 pytest 输出**：默认情况下，`colcon test` 不会实时显示测试输出，要实时查看 `pytest` 输出，可添加以下参数：
  ```bash
  colcon test --event-handlers console_cohesion+
  ```

### 6. 使用 ROS Build Farm 测试你的代码

ROS 2 Build Farm（构建农场）是一个自动化构建和测试系统，它不仅能自动构建二进制包，还能在 PR（Pull Request）合并前自动编译和运行所有测试，确保代码质量。

要启用 PR 测试，需要满足以下条件：

1. GitHub 用户 `@ros-pull-request-builder` 有权访问仓库。
2. 仓库已设置 webhook。
3. 包已在 rosdistro 中编入索引。
4. `test_pull_requests` 标志为 true。

**设置方法简述**：

- 在 GitHub 组织或仓库设置中邀请 `ros-pull-request-builder` 用户。
- 配置 webhook，Payload URL 填写 `https://build.ros2.org/ghprbhook/`，并勾选"问题评论"和"拉取请求"事件。
- 在 rosdistro 的 distribution.yaml 中为对应包设置 `test_pull_requests: true`。

> 详细配置方法和注意事项可参考 [REP 143](https://www.ros.org/reps/rep-0143.html) 及 rosdistro 官方文档。

## 二、ROS 2 测试体系详解

### 1. ROS 2 通信机制测试

#### 1.1 Python 话题通信测试

使用 `pytest` 结合 `rclpy` 测试话题通信：

```python
import pytest
import rclpy
from rclpy.node import Node
from std_msgs.msg import String
import time

class TestTopicCommunication:
    @pytest.fixture(autouse=True)
    def setup(self):
        rclpy.init()
        self.node = Node('test_node')
        yield
        self.node.destroy_node()
        rclpy.shutdown()

    def test_topic_publish_subscribe(self):
        # 创建发布者
        publisher = self.node.create_publisher(String, 'test_topic', 10)
        
        # 创建订阅者
        received_messages = []
        subscription = self.node.create_subscription(
            String, 'test_topic',
            lambda msg: received_messages.append(msg.data), 10)

        # 发布测试消息
        test_msg = String()
        test_msg.data = "Hello, ROS 2!"
        publisher.publish(test_msg)

        # 等待消息接收
        start_time = time.time()
        while not received_messages and time.time() - start_time < 5.0:
            rclpy.spin_once(self.node, timeout_sec=0.1)

        # 验证消息内容
        assert len(received_messages) > 0
        assert received_messages[0] == "Hello, ROS 2!"
```

#### 1.2 服务响应测试

```python
import pytest
import rclpy
from rclpy.node import Node
from example_interfaces.srv import AddTwoInts
import time

class TestServiceCommunication:
    @pytest.fixture(autouse=True)
    def setup(self):
        rclpy.init()
        self.node = Node('service_test_node')
        yield
        self.node.destroy_node()
        rclpy.shutdown()

    def test_service_response(self):
        # 创建服务客户端
        client = self.node.create_client(AddTwoInts, 'add_two_ints')
        
        # 等待服务可用
        assert client.wait_for_service(timeout_sec=5.0)

        # 创建请求
        request = AddTwoInts.Request()
        request.a = 5
        request.b = 3

        # 发送请求
        future = client.call_async(request)
        
        # 等待响应
        rclpy.spin_until_future_complete(self.node, future, timeout_sec=5.0)
        
        # 验证响应
        response = future.result()
        assert response.sum == 8
```

#### 1.3 动作测试

```python
import pytest
import rclpy
from rclpy.node import Node
from rclpy.action import ActionClient
from example_interfaces.action import Fibonacci
import time

class TestActionCommunication:
    @pytest.fixture(autouse=True)
    def setup(self):
        rclpy.init()
        self.node = Node('action_test_node')
        yield
        self.node.destroy_node()
        rclpy.shutdown()

    def test_action_goal(self):
        # 创建动作客户端
        client = ActionClient(self.node, Fibonacci, 'fibonacci')

        # 等待动作服务器可用
        assert client.wait_for_server(timeout_sec=5.0)

        # 创建目标
        goal_msg = Fibonacci.Goal()
        goal_msg.order = 10

        # 发送目标
        goal_handle_future = client.send_goal_async(goal_msg)
        rclpy.spin_until_future_complete(self.node, goal_handle_future, timeout_sec=5.0)

        goal_handle = goal_handle_future.result()
        assert goal_handle is not None

        # 等待结果
        result_future = goal_handle.get_result_async()
        rclpy.spin_until_future_complete(self.node, result_future, timeout_sec=10.0)

        result = result_future.result()
        assert len(result.result.sequence) == 10
```

### 2. 集成测试与系统测试

#### 2.1 多节点集成测试

使用 `launch_testing` 框架编写系统级测试：

```python
import launch
import launch_ros.actions
import launch_testing.actions
from launch import LaunchDescription
from launch_testing.asserts import assertSequentialStdout
import unittest

def generate_test_description():
    # 启动发布者节点
    publisher_node = launch_ros.actions.Node(
        package='my_package',
        executable='publisher_node',
        name='test_publisher'
    )
    
    # 启动订阅者节点
    subscriber_node = launch_ros.actions.Node(
        package='my_package',
        executable='subscriber_node',
        name='test_subscriber'
    )
    
    return LaunchDescription([
        publisher_node,
        subscriber_node,
        launch_testing.actions.ReadyToTest()
    ])

class TestSystemIntegration(unittest.TestCase):
    def test_system_communication(self, proc_output):
        # 等待系统启动
        proc_output.assertWaitFor('Publisher started', timeout=10)
        proc_output.assertWaitFor('Subscriber started', timeout=10)
        
        # 验证消息通信
        proc_output.assertWaitFor('Message received: Hello', timeout=15)
```

#### 2.2 使用 pytest 进行集成测试

```python
import pytest
import rclpy
from rclpy.node import Node
from std_msgs.msg import String
import threading
import time

class TestSystemIntegration:
    @pytest.fixture(autouse=True)
    def setup(self):
        rclpy.init()
        self.publisher_node = Node('publisher_test_node')
        self.subscriber_node = Node('subscriber_test_node')
        yield
        self.publisher_node.destroy_node()
        self.subscriber_node.destroy_node()
        rclpy.shutdown()

    def test_system_communication(self):
        # 创建发布者和订阅者
        publisher = self.publisher_node.create_publisher(String, 'test_topic', 10)
        received_messages = []
        subscription = self.subscriber_node.create_subscription(
            String, 'test_topic',
            lambda msg: received_messages.append(msg.data), 10)

        # 在单独线程中运行订阅者
        def spin_subscriber():
            rclpy.spin(self.subscriber_node)

        subscriber_thread = threading.Thread(target=spin_subscriber)
        subscriber_thread.start()

        # 发布消息
        test_msg = String()
        test_msg.data = "System test message"
        publisher.publish(test_msg)

        # 等待消息接收
        time.sleep(2.0)

        # 停止订阅者
        self.subscriber_node.destroy_node()
        subscriber_thread.join()

        # 验证消息
        assert len(received_messages) > 0
        assert received_messages[0] == "System test message"
```

### 3. 测试覆盖率工具

#### 3.1 Python 测试覆盖率

使用 `pytest-cov` 生成覆盖率报告：

```bash
# 安装 pytest-cov
pip install pytest-cov

# 运行测试并生成覆盖率报告
colcon test --packages-select my_package --pytest-args --cov=my_package --cov-report=html
```

在 `setup.py` 中添加覆盖率依赖：

```python
setup(
    # ... 其他配置
    tests_require=[
        'pytest',
        'pytest-cov',
    ],
    # ... 其他配置
)
```

#### 3.2 覆盖率配置文件

创建 `.coveragerc` 文件：

```ini
[run]
source = my_package
omit = 
    */tests/*
    */test_*
    */__pycache__/*

[report]
exclude_lines =
    pragma: no cover
    def __repr__
    raise AssertionError
    raise NotImplementedError
```

### 4. ROS 2 特定测试工具

#### 4.1 ament_lint 系列工具

```bash
# 检查版权信息
colcon test --packages-select my_package --ctest-args -R ament_copyright

# 检查 Python 代码规范
colcon test --packages-select my_package --ctest-args -R ament_flake8

# 检查 xmllint
colcon test --packages-select my_package --ctest-args -R ament_xmllint

# 检查 uncrustify
colcon test --packages-select my_package --ctest-args -R ament_uncrustify
```

#### 4.2 配置 lint 工具

在 `package.xml` 中添加测试依赖：

```xml
<test_depend>ament_copyright</test_depend>
<test_depend>ament_flake8</test_depend>
<test_depend>ament_xmllint</test_depend>
<test_depend>ament_uncrustify</test_depend>
```

## 三、ros2_tracing 深度跟踪分析

### 1. 自定义跟踪点

#### 1.1 Python 中的自定义跟踪点

```python
import tracetools.trace

class MyAlgorithm:
    def __init__(self):
        self.step_number = 0

    def process_data(self):
        # 添加自定义跟踪点
        tracetools.trace.tracepoint(
            'my_algorithm_start',
            'Algorithm processing started'
        )
        
        # 算法处理逻辑
        self.perform_computation()
        
        tracetools.trace.tracepoint(
            'my_algorithm_end',
            'Algorithm processing completed'
        )
    
    def perform_computation(self):
        tracetools.trace.tracepoint(
            'computation_step',
            f'Computing step {self.step_number}'
        )
        # 计算逻辑
        self.step_number += 1
```

### 2. 多维度性能分析

#### 2.1 端到端延迟分析

```python
import tracetools_analysis
from tracetools_analysis import CallbackDuration

# 分析消息从发布到接收的延迟
def analyze_end_to_end_latency(trace_path):
    # 获取发布事件
    publish_events = tracetools_analysis.get_publish_events(trace_path)
    
    # 获取订阅回调事件
    callback_events = tracetools_analysis.get_callback_events(trace_path)
    
    # 计算端到端延迟
    latencies = []
    for pub_event in publish_events:
        for cb_event in callback_events:
            if (pub_event.topic_name == cb_event.topic_name and
                pub_event.timestamp < cb_event.timestamp):
                latency = cb_event.timestamp - pub_event.timestamp
                latencies.append(latency)
    
    return latencies
```

#### 2.2 线程调度分析

```python
def analyze_thread_scheduling(trace_path):
    # 获取线程调度事件
    scheduling_events = tracetools_analysis.get_scheduling_events(trace_path)
    
    # 分析 executor 调度延迟
    executor_delays = []
    for event in scheduling_events:
        if 'executor' in event.thread_name:
            executor_delays.append(event.delay)
    
    return executor_delays
```

### 3. 与其他工具结合

#### 3.1 导出为 CSV 格式

```python
import pandas as pd

def export_trace_to_csv(trace_path, output_file):
    # 获取跟踪数据
    events = tracetools_analysis.get_all_events(trace_path)
    
    # 转换为 DataFrame
    df = pd.DataFrame([
        {
            'timestamp': event.timestamp,
            'event_type': event.event_type,
            'thread_name': event.thread_name,
            'topic_name': getattr(event, 'topic_name', ''),
            'duration': getattr(event, 'duration', 0)
        }
        for event in events
    ])
    
    # 导出为 CSV
    df.to_csv(output_file, index=False)
```

#### 3.2 与 Trace Compass 结合

```bash
# 将跟踪数据转换为 CTF 格式
babeltrace ~/.ros/tracing/session_name --format=ctf -o trace_ctf

# 在 Trace Compass 中打开 trace_ctf 目录
```

## 四、日志记录高级功能

### 1. rosout 话题与日志关系

#### 1.1 查看全局日志

```bash
# 实时查看所有节点的日志
ros2 topic echo /rosout

# 过滤特定节点的日志
ros2 topic echo /rosout | grep "my_node"

# 查看日志级别
ros2 topic echo /rosout | grep "ERROR"
```

#### 1.2 禁用 rosout 话题

```python
# Python 版本
node = Node('my_node', enable_rosout=False)
```

### 2. 日志轮转配置

#### 2.1 使用 logrotate

创建 `/etc/logrotate.d/ros2` 配置文件：

```
~/.ros/log/*.log {
    daily
    rotate 7
    compress
    delaycompress
    missingok
    notifempty
    create 644 $USER $USER
}
```

#### 2.2 使用 rcutils 配置

```bash
# 设置单个日志文件大小上限（字节）
export RCUTILS_LOGGING_MAX_OUTPUT_SIZE=10485760  # 10MB

# 设置保留的日志文件数量
export RCUTILS_LOGGING_MAX_FILES=5
```

### 3. 远程日志系统

#### 3.1 与 ELK 栈集成

```python
import logging
from elasticsearch import Elasticsearch

class ElasticsearchHandler(logging.Handler):
    def __init__(self, es_host='localhost', es_port=9200):
        super().__init__()
        self.es = Elasticsearch([{'host': es_host, 'port': es_port}])
    
    def emit(self, record):
        try:
            log_entry = {
                'timestamp': record.created,
                'level': record.levelname,
                'logger': record.name,
                'message': record.getMessage(),
                'module': record.module,
                'function': record.funcName
            }
            self.es.index(index='ros2-logs', body=log_entry)
        except Exception:
            self.handleError(record)

# 使用示例
def setup_elasticsearch_logging():
    logger = logging.getLogger('my_ros2_node')
    handler = ElasticsearchHandler('localhost', 9200)
    logger.addHandler(handler)
    logger.setLevel(logging.INFO)
```

#### 3.2 自定义日志格式化

```python
import logging
import json
from datetime import datetime

class JSONFormatter(logging.Formatter):
    def format(self, record):
        log_entry = {
            'timestamp': datetime.utcnow().isoformat(),
            'level': record.levelname,
            'logger': record.name,
            'message': record.getMessage(),
            'module': record.module,
            'function': record.funcName,
            'line': record.lineno
        }
        return json.dumps(log_entry)

# 使用示例
def setup_json_logging():
    logger = logging.getLogger('my_ros2_node')
    handler = logging.StreamHandler()
    formatter = JSONFormatter()
    handler.setFormatter(formatter)
    logger.addHandler(handler)
    logger.setLevel(logging.INFO)
```

## 五、监控工具详解

### 1. rqt 工具集

#### 1.1 rqt_graph - 可视化节点通信拓扑

```bash
# 启动 rqt_graph
rqt_graph

# 或者直接指定插件
rqt --force-discover --standalone rqt_graph.ros_graph
```

#### 1.2 rqt_logger_level - 图形化调整日志级别

```bash
# 启动日志级别管理器
rqt_logger_level
```

#### 1.3 rqt_monitor - 监控话题统计信息

```bash
# 启动话题监控器
rqt_monitor
```

#### 1.4 rqt_reconfigure - 动态配置参数

```bash
# 启动参数重配置工具
rqt_reconfigure
```

### 2. 命令行监控工具深入用法

#### 2.1 话题频率监控

```bash
# 监控话题发布频率
ros2 topic hz /chatter

# 监控多个话题
ros2 topic hz /chatter /cmd_vel /odom

# 设置统计窗口大小
ros2 topic hz /chatter --window 10
```

#### 2.2 话题带宽监控

```bash
# 监控话题带宽使用
ros2 topic bw /chatter

# 监控多个话题带宽
ros2 topic bw /chatter /cmd_vel

# 设置统计窗口
ros2 topic bw /chatter --window 5
```

#### 2.3 服务调用测试

```bash
# 调用服务并查看响应
ros2 service call /add_two_ints example_interfaces/srv/AddTwoInts "{a: 5, b: 3}"

# 持续调用服务
ros2 service call /add_two_ints example_interfaces/srv/AddTwoInts "{a: 5, b: 3}" --repeat 10
```

#### 2.4 动作测试

```bash
# 发送动作目标
ros2 action send_goal /fibonacci example_interfaces/action/Fibonacci "{order: 10}"

# 发送目标并等待结果
ros2 action send_goal /fibonacci example_interfaces/action/Fibonacci "{order: 10}" --feedback

# 取消动作
ros2 action cancel_goal /fibonacci
```

### 3. ros2doctor 系统检查工具

```bash
# 运行完整系统检查
ros2 doctor

# 检查特定组件
ros2 doctor --report

# 检查网络配置
ros2 doctor --report-format html

# 检查环境变量
ros2 doctor --report-format markdown
```

## 六、主题统计与参数监控补充

### 1. Python 版本的主题统计

```python
import rclpy
from rclpy.node import Node
from rclpy.subscription_options import SubscriptionOptions
from std_msgs.msg import String

class MinimalSubscriberWithTopicStatistics(Node):
    def __init__(self):
        super().__init__('minimal_subscriber_with_topic_statistics')
        
        # 创建订阅选项
        options = SubscriptionOptions()
        # 启用主题统计
        options.topic_stats_options.state = rclpy.TopicStatisticsState.ENABLE
        # 设置统计消息发布周期为 10 秒
        options.topic_stats_options.publish_period = 10.0
        
        # 创建订阅者
        self.subscription = self.create_subscription(
            String,
            'topic',
            self.topic_callback,
            10,
            options=options
        )
    
    def topic_callback(self, msg):
        self.get_logger().info(f'I heard: "{msg.data}"')

def main():
    rclpy.init()
    node = MinimalSubscriberWithTopicStatistics()
    rclpy.spin(node)
    rclpy.shutdown()

if __name__ == '__main__':
    main()
```

### 2. 参数事件话题监控

#### 2.1 Python 版本参数事件监控

```python
import rclpy
from rclpy.node import Node
from rcl_interfaces.msg import ParameterEvent

class ParameterMonitor(Node):
    def __init__(self):
        super().__init__('parameter_monitor')
        
        # 订阅参数事件话题
        self.param_subscription = self.create_subscription(
            ParameterEvent,
            '/parameter_events',
            self.parameter_callback,
            10
        )
    
    def parameter_callback(self, event):
        self.get_logger().info(f'Parameter event from node: {event.node}')
        
        for param in event.changed_parameters:
            self.get_logger().info(
                f'Parameter changed: {param.name} = {param.value.string_value}'
            )

def main():
    rclpy.init()
    node = ParameterMonitor()
    rclpy.spin(node)
    rclpy.shutdown()

if __name__ == '__main__':
    main()
```

#### 2.2 参数监控工具类

```python
import rclpy
from rclpy.node import Node
from rcl_interfaces.msg import ParameterEvent
from typing import Dict, Any
import json

class ParameterMonitorTool(Node):
    def __init__(self):
        super().__init__('parameter_monitor_tool')
        
        # 存储参数历史
        self.parameter_history = {}
        
        # 订阅参数事件话题
        self.param_subscription = self.create_subscription(
            ParameterEvent,
            '/parameter_events',
            self.parameter_callback,
            10
        )
    
    def parameter_callback(self, event):
        node_name = event.node
        
        if node_name not in self.parameter_history:
            self.parameter_history[node_name] = {}
        
        for param in event.changed_parameters:
            param_name = param.name
            param_value = self._extract_parameter_value(param.value)
            
            if param_name not in self.parameter_history[node_name]:
                self.parameter_history[node_name][param_name] = []
            
            self.parameter_history[node_name][param_name].append({
                'timestamp': self.get_clock().now().nanoseconds,
                'value': param_value
            })
            
            self.get_logger().info(
                f'Parameter changed: {node_name}.{param_name} = {param_value}'
            )
    
    def _extract_parameter_value(self, value):
        """提取参数值"""
        if value.type == 1:  # bool
            return value.bool_value
        elif value.type == 2:  # integer
            return value.integer_value
        elif value.type == 3:  # double
            return value.double_value
        elif value.type == 4:  # string
            return value.string_value
        elif value.type == 5:  # byte array
            return list(value.byte_array_value)
        elif value.type == 6:  # bool array
            return list(value.bool_array_value)
        elif value.type == 7:  # integer array
            return list(value.integer_array_value)
        elif value.type == 8:  # double array
            return list(value.double_array_value)
        elif value.type == 9:  # string array
            return list(value.string_array_value)
        else:
            return "unknown"
    
    def export_history(self, filename: str):
        """导出参数历史到文件"""
        with open(filename, 'w') as f:
            json.dump(self.parameter_history, f, indent=2)
        
        self.get_logger().info(f'Parameter history exported to {filename}')

def main():
    rclpy.init()
    node = ParameterMonitorTool()
    
    try:
        rclpy.spin(node)
    except KeyboardInterrupt:
        # 导出历史记录
        node.export_history('parameter_history.json')
    
    rclpy.shutdown()

if __name__ == '__main__':
    main()
```

## 七、其他实用工具

### 1. ros2 bag 在测试与监控中的应用

#### 1.1 录制话题数据

```bash
# 录制所有话题
ros2 bag record -a

# 录制特定话题
ros2 bag record /chatter /cmd_vel

# 录制时设置存储格式
ros2 bag record -a --storage sqlite3

# 设置录制时长
ros2 bag record -a --duration 60
```

#### 1.2 回放数据测试

```bash
# 回放录制的数据
ros2 bag play my_recording

# 回放时设置播放速度
ros2 bag play my_recording --rate 2.0

# 循环回放
ros2 bag play my_recording --loop
```

#### 1.3 离线数据分析

```bash
# 查看录制信息
ros2 bag info my_recording

# 查看话题统计
ros2 bag info my_recording --show-topic-statistics

# 导出为其他格式
ros2 bag export my_recording --output-format csv
```

### 2. 持续集成（CI）配置示例

#### 2.1 GitHub Actions 配置

创建 `.github/workflows/ci.yml`：

```yaml
name: ROS 2 Python CI

on:
  push:
    branches: [ main, develop ]
  pull_request:
    branches: [ main ]

jobs:
  build-and-test:
    runs-on: ubuntu-20.04
    
    steps:
    - uses: actions/checkout@v3
    
    - name: Setup Python
      uses: actions/setup-python@v4
      with:
        python-version: '3.8'
    
    - name: Setup ROS 2
      uses: ros-tooling/setup-ros-docker@v0.3
      with:
        required-ros-distributions: humble
    
    - name: Install dependencies
      run: |
        rosdep update
        rosdep install --from-paths src --ignore-src -y
        pip install pytest pytest-cov
    
    - name: Build
      run: |
        colcon build --packages-select my_python_package
    
    - name: Run tests
      run: |
        colcon test --packages-select my_python_package --event-handlers console_cohesion+
    
    - name: Generate test results
      run: |
        colcon test-result --all --verbose
    
    - name: Generate coverage report
      run: |
        colcon test --packages-select my_python_package --pytest-args --cov=my_package --cov-report=html
    
    - name: Upload coverage to Codecov
      uses: codecov/codecov-action@v3
      with:
        file: build/my_python_package/htmlcov/index.html
```

#### 2.2 GitLab CI 配置

创建 `.gitlab-ci.yml`：

```yaml
stages:
  - build
  - test
  - coverage

variables:
  ROS_DISTRO: "humble"

build:
  stage: build
  image: osrf/ros:humble-desktop
  script:
    - apt-get update && apt-get install -y python3-pip
    - pip3 install colcon-common-extensions pytest pytest-cov
    - rosdep update
    - rosdep install --from-paths src --ignore-src -y
    - colcon build --packages-select my_python_package

test:
  stage: test
  image: osrf/ros:humble-desktop
  script:
    - pip3 install colcon-common-extensions pytest
    - colcon test --packages-select my_python_package --event-handlers console_cohesion+
    - colcon test-result --all --verbose
  artifacts:
    reports:
      junit: build/test_results/**/test_results.xml

coverage:
  stage: coverage
  image: osrf/ros:humble-desktop
  script:
    - pip3 install colcon-common-extensions pytest pytest-cov
    - colcon test --packages-select my_python_package --pytest-args --cov=my_package --cov-report=html
  artifacts:
    paths:
      - build/my_python_package/htmlcov/
    expire_in: 1 week
```

### 3. 版本兼容性说明

#### 3.1 ROS 2 发行版差异

| 功能 | Humble | Iron | Rolling |
|------|--------|------|---------|
| ros2 trace | 基础功能 | 完整功能 | 最新功能 |
| 自定义跟踪点 | 部分支持 | 完整支持 | 完整支持 |
| 参数事件 | 完整支持 | 完整支持 | 完整支持 |
| 主题统计 | 完整支持 | 完整支持 | 完整支持 |

#### 3.2 工具版本要求

```bash
# 检查 ROS 2 版本
ros2 --version

# 检查工具版本
ros2 trace --version
ros2 bag --version
rqt --version

# 检查 Python 包版本
pip list | grep -E "(pytest|rclpy|tracetools)"
```

### 4. Python 特定调试技巧

#### 4.1 使用 pdb 调试

```python
import pdb

def my_function():
    x = 5
    y = 10
    pdb.set_trace()  # 设置断点
    result = x + y
    return result
```

#### 4.2 使用 pytest 调试

```bash
# 运行测试并进入调试模式
pytest test_my_function.py -s --pdb

# 在失败时进入调试模式
pytest test_my_function.py -s --pdb-fail
```

#### 4.3 使用 ipdb 调试

```python
import ipdb

def my_function():
    x = 5
    y = 10
    ipdb.set_trace()  # 设置断点，提供更好的交互体验
    result = x + y
    return result
```

---

通过以上内容，我们全面介绍了 ROS 2 的 Python 测试、跟踪、日志记录和监控体系。这些工具和技术是构建高质量 ROS 2 Python 应用程序的基础，掌握它们可以显著提高开发效率和系统可靠性。建议在实际项目中根据具体需求选择合适的工具组合，并建立完善的测试和监控流程。 