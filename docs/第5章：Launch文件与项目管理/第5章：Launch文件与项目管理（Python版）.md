# 第5章：Launch文件与大型项目管理（Python版）

上节课我们进行了接口的开发实战，自己编程实现了各种各样的ROS2接口。
恭喜你，已经正式小学毕业啦！接下来，你将一步步走入中学——ROS2应用世界。

---

## 一、ROS2 Launch文件

### 1. 什么是Launch文件？

一句话概括：**Launch是ROS2的"一键启动器"**。

在实际项目开发中，往往需要同时启动多个节点、配置参数、设置环境变量等。手动一个个输入命令既繁琐又容易出错。Launch文件就是为了解决这些问题而诞生的。

### 2. Launch文件的主要功能

- **节点启动**：可以同时启动多个 ROS2 节点。
- **参数配置**：为每个节点设置参数，避免在命令行中手动输入大量参数。
- **环境设置**：配置 ROS2 环境变量，如命名空间、日志级别等。
- **条件启动**：支持基于条件或参数的选择性启动。
- **事件处理**：处理节点的生命周期事件，如启动、关闭等。

通过Launch文件，你可以一键启动整个项目，极大提升开发效率。

---

## 二、事件处理详解

在ROS2中，事件处理是系统响应外部或内部变化的核心机制。事件处理不仅仅局限于消息和服务，还包括节点生命周期、定时器、守护条件等多种场景。下面详细介绍ROS2中的主要事件类型及其处理方式。

### 1. 消息回调（Message Callback）

**定义**：当节点订阅的主题（Topic）收到新消息时，自动触发回调函数。

**用法示例（Python）：**
```python
def topic_callback(self, msg):
    self.get_logger().info(f'收到消息: "{msg.data}"')

self.subscription = self.create_subscription(
    String, 'chatter', self.topic_callback, 10)
```

---

### 2. 服务回调（Service Callback）

**定义**：当节点作为服务端，收到服务请求时，自动触发回调函数。

**用法示例（Python）：**
```python
def add_callback(self, request, response):
    response.sum = request.a + request.b
    self.get_logger().info(f'服务请求: {request.a} + {request.b} = {response.sum}')
    return response

self.service = self.create_service(
    AddTwoInts, 'add_two_ints', self.add_callback)
```

---

### 3. 动作回调（Action Callback）

**定义**：动作（Action）是一种长时间运行的任务，包含目标（Goal）、反馈（Feedback）、结果（Result）等事件。每种事件都可以注册回调。

**用法示例（Python）：**
```python
def execute_callback(self, goal_handle):
    self.get_logger().info('执行目标...')
    # 处理目标
    return result

self.action_server = ActionServer(
    self, MyAction, 'do_something', execute_callback=self.execute_callback)
```

---

### 4. 定时器回调（Timer Callback）

**定义**：定时器用于周期性地执行某个函数。

**用法示例（Python）：**
```python
self.timer = self.create_timer(0.5, self.timer_callback)  # 0.5秒周期
```

---

### 5. 守护条件（Guard Condition）

**定义**：守护条件是一种特殊的事件触发器，常用于唤醒等待中的线程或触发状态机转换。

**用法场景**：  
- 多线程同步
- 状态切换
- 复杂事件组合

**用法示例（Python）：**
```python
from rclpy.guard_condition import GuardCondition

guard_condition = GuardCondition(self.context)
guard_condition.trigger()  # 主动触发事件
```

---

### 6. 节点生命周期事件（Lifecycle Events）

**定义**：ROS2支持节点生命周期管理，节点可以处于不同的状态（如未配置、已配置、激活、非激活等），每个状态切换都可以注册回调。

**用法示例（Python）：**
```python
from rclpy_lifecycle import LifecycleNode

class MyLifecycleNode(LifecycleNode):
    def on_activate(self, state):
        # 激活时的回调
        return state
```

---

### 7. 事件处理的实际应用

- **自动重启节点**：当节点异常退出时，通过事件处理机制自动重启。
- **动态参数更新**：参数变化时触发回调，动态调整节点行为。
- **系统健康监控**：通过定时器和守护条件，实时监控系统状态并响应异常。

---

### 8. 事件处理的注意事项

- 回调函数应尽量简洁，避免阻塞主线程。
- 复杂逻辑建议放到异步线程或任务队列中处理。
- 注意线程安全，避免数据竞争。

---

## 三、条件启动机制

ROS2 的条件启动机制允许节点根据特定条件（如参数值、外部状态等）有选择地执行某些操作或启动特定功能。

### 1. 参数检查

节点可以在初始化时检查参数值，根据参数值决定是否启动特定功能：

```python
enable_feature = self.declare_parameter('enable_feature', False).get_parameter_value().bool_value
if enable_feature:
    # 启动特定功能
```

### 2. 状态检查

节点可以在运行时检查外部状态，根据状态决定是否执行特定操作：

```python
if self.some_status == 'ready':
    # 执行操作
```

### 3. 启动条件与 Launch 文件

在 ROS2 的启动文件（Launch Files）中，可以使用条件表达式控制节点的启动。例如：

```python
from launch import LaunchDescription
from launch_ros.actions import Node
from launch.conditions import IfCondition
from launch.substitutions import LaunchConfiguration

def generate_launch_description():
    return LaunchDescription([
        Node(
            package='demo_nodes_py',
            executable='talker',
            condition=IfCondition(LaunchConfiguration('enable_talker'))
        ),
    ])
```

通过设置`enable_talker`参数，可以灵活控制节点是否启动。

---

## 四、完整事件处理示例

下面给出一个**完整的事件处理示例**，涵盖消息回调、服务回调和定时器回调，帮助你全面理解ROS2事件处理的实际用法。

### 示例：综合事件处理节点（Python）

假设文件名为：`src/python_interface_demo/src/event_demo_node.py`

```python
#!/usr/bin/env python3
import rclpy
from rclpy.node import Node
from std_msgs.msg import String
from example_interfaces.srv import AddTwoInts

class EventDemoNode(Node):
    def __init__(self):
        super().__init__('event_demo_node')
        
        # 订阅话题
        self.subscription = self.create_subscription(
            String, 'chatter', self.topic_callback, 10)
        
        # 创建服务
        self.service = self.create_service(
            AddTwoInts, 'add_two_ints', self.add_callback)
        
        # 定时器，每秒触发一次
        self.timer = self.create_timer(1.0, self.timer_callback)
        
        # 创建发布者
        self.publisher = self.create_publisher(String, 'chatter', 10)
        
        self.get_logger().info('事件处理节点已启动。')
    
    def topic_callback(self, msg):
        """消息回调函数"""
        self.get_logger().info(f'收到消息: "{msg.data}"')
    
    def add_callback(self, request, response):
        """服务回调函数"""
        response.sum = request.a + request.b
        self.get_logger().info(f'服务请求: {request.a} + {request.b} = {response.sum}')
        return response
    
    def timer_callback(self):
        """定时器回调函数"""
        message = String()
        message.data = '定时发布消息'
        self.publisher.publish(message)
        self.get_logger().info(f'定时器发布: "{message.data}"')

def main(args=None):
    rclpy.init(args=args)
    node = EventDemoNode()
    
    try:
        rclpy.spin(node)
    except KeyboardInterrupt:
        pass
    finally:
        node.destroy_node()
        rclpy.shutdown()

if __name__ == '__main__':
    main()
```

#### setup.py 添加

在`python_interface_demo/setup.py`中添加：

```python
entry_points={
    'console_scripts': [
        'event_demo_node = python_interface_demo.event_demo_node:main',
    ],
},
```

#### 启动节点

安装后，运行：

```bash
ros2 run python_interface_demo event_demo_node
```

#### 测试方法

- **测试定时器发布**：  
  终端会每秒输出一次"定时发布消息"。
- **测试消息回调**：  
  另开终端，发布消息：  
  `ros2 topic pub /chatter std_msgs/msg/String "data: '你好，事件！'"`
- **测试服务回调**：  
  另开终端，调用服务：  
  `ros2 service call /add_two_ints example_interfaces/srv/AddTwoInts "{a: 3, b: 5}"`

---

## 五、Launch文件编写示例

### 1. 基础Launch文件

创建一个简单的Launch文件来启动多个节点：

```python
# launch/event_demo_launch.py
from launch import LaunchDescription
from launch_ros.actions import Node

def generate_launch_description():
    return LaunchDescription([
        Node(
            package='python_interface_demo',
            executable='event_demo_node',
            name='event_demo_node',
            output='screen'
        ),
        Node(
            package='demo_nodes_py',
            executable='talker',
            name='talker_node',
            output='screen'
        )
    ])
```

### 2. 带参数的Launch文件

```python
# launch/parameterized_launch.py
from launch import LaunchDescription
from launch_ros.actions import Node
from launch.substitutions import LaunchConfiguration
from launch.actions import DeclareLaunchArgument

def generate_launch_description():
    # 声明参数
    enable_timer_arg = DeclareLaunchArgument(
        'enable_timer',
        default_value='true',
        description='是否启用定时器'
    )
    
    timer_period_arg = DeclareLaunchArgument(
        'timer_period',
        default_value='1.0',
        description='定时器周期（秒）'
    )

    return LaunchDescription([
        enable_timer_arg,
        timer_period_arg,
        Node(
            package='python_interface_demo',
            executable='event_demo_node',
            name='event_demo_node',
            parameters=[{
                'enable_timer': LaunchConfiguration('enable_timer'),
                'timer_period': LaunchConfiguration('timer_period')
            }],
            output='screen'
        )
    ])
```

### 3. 条件启动Launch文件

```python
# launch/conditional_launch.py
from launch import LaunchDescription
from launch_ros.actions import Node
from launch.conditions import IfCondition, UnlessCondition
from launch.substitutions import LaunchConfiguration
from launch.actions import DeclareLaunchArgument

def generate_launch_description():
    # 声明参数
    enable_talker_arg = DeclareLaunchArgument(
        'enable_talker',
        default_value='true',
        description='是否启动talker节点'
    )
    
    enable_listener_arg = DeclareLaunchArgument(
        'enable_listener',
        default_value='true',
        description='是否启动listener节点'
    )

    return LaunchDescription([
        enable_talker_arg,
        enable_listener_arg,
        
        # 条件启动talker节点
        Node(
            package='demo_nodes_py',
            executable='talker',
            name='talker_node',
            condition=IfCondition(LaunchConfiguration('enable_talker')),
            output='screen'
        ),
        
        # 条件启动listener节点
        Node(
            package='demo_nodes_py',
            executable='listener',
            name='listener_node',
            condition=IfCondition(LaunchConfiguration('enable_listener')),
            output='screen'
        )
    ])
```

### 4. 使用Launch文件

```bash
# 基础启动
ros2 launch python_interface_demo event_demo_launch.py

# 带参数启动
ros2 launch python_interface_demo parameterized_launch.py enable_timer:=false timer_period:=2.0

# 条件启动
ros2 launch python_interface_demo conditional_launch.py enable_talker:=false
```

---

## 六、高级事件处理示例

### 1. 带参数的事件处理节点

```python
#!/usr/bin/env python3
import rclpy
from rclpy.node import Node
from std_msgs.msg import String
from example_interfaces.srv import AddTwoInts

class ParameterizedEventNode(Node):
    def __init__(self):
        super().__init__('parameterized_event_node')
        
        # 声明参数
        self.declare_parameter('enable_timer', True)
        self.declare_parameter('timer_period', 1.0)
        self.declare_parameter('message_prefix', 'Hello')
        
        # 获取参数值
        self.enable_timer = self.get_parameter('enable_timer').get_parameter_value().bool_value
        self.timer_period = self.get_parameter('timer_period').get_parameter_value().double_value
        self.message_prefix = self.get_parameter('message_prefix').get_parameter_value().string_value
        
        # 订阅话题
        self.subscription = self.create_subscription(
            String, 'chatter', self.topic_callback, 10)
        
        # 创建服务
        self.service = self.create_service(
            AddTwoInts, 'add_two_ints', self.add_callback)
        
        # 创建发布者
        self.publisher = self.create_publisher(String, 'chatter', 10)
        
        # 条件创建定时器
        if self.enable_timer:
            self.timer = self.create_timer(self.timer_period, self.timer_callback)
            self.get_logger().info(f'定时器已启用，周期: {self.timer_period}秒')
        else:
            self.get_logger().info('定时器已禁用')
        
        self.get_logger().info(f'参数化事件处理节点已启动。消息前缀: {self.message_prefix}')
    
    def topic_callback(self, msg):
        """消息回调函数"""
        self.get_logger().info(f'收到消息: "{msg.data}"')
    
    def add_callback(self, request, response):
        """服务回调函数"""
        response.sum = request.a + request.b
        self.get_logger().info(f'服务请求: {request.a} + {request.b} = {response.sum}')
        return response
    
    def timer_callback(self):
        """定时器回调函数"""
        message = String()
        message.data = f'{self.message_prefix} - 定时发布消息'
        self.publisher.publish(message)
        self.get_logger().info(f'定时器发布: "{message.data}"')

def main(args=None):
    rclpy.init(args=args)
    node = ParameterizedEventNode()
    
    try:
        rclpy.spin(node)
    except KeyboardInterrupt:
        pass
    finally:
        node.destroy_node()
        rclpy.shutdown()

if __name__ == '__main__':
    main()
```

### 2. 动态参数更新

```python
#!/usr/bin/env python3
import rclpy
from rclpy.node import Node
from rcl_interfaces.msg import SetParametersResult
from std_msgs.msg import String

class DynamicParameterNode(Node):
    def __init__(self):
        super().__init__('dynamic_parameter_node')
        
        # 声明参数
        self.declare_parameter('message_rate', 1.0)
        self.declare_parameter('message_text', 'Hello World')
        
        # 注册参数回调
        self.add_on_set_parameters_callback(self.parameter_callback)
        
        # 创建定时器
        self.timer = self.create_timer(1.0, self.timer_callback)
        self.publisher = self.create_publisher(String, 'dynamic_chatter', 10)
        
        self.get_logger().info('动态参数节点已启动')
    
    def parameter_callback(self, params):
        """参数更新回调"""
        result = SetParametersResult()
        result.successful = True
        
        for param in params:
            if param.name == 'message_rate':
                if param.value.double_value > 0:
                    # 更新定时器周期
                    self.timer.cancel()
                    self.timer = self.create_timer(param.value.double_value, self.timer_callback)
                    self.get_logger().info(f'定时器周期已更新为: {param.value.double_value}秒')
                else:
                    result.successful = False
                    result.reason = '消息频率必须大于0'
            
            elif param.name == 'message_text':
                self.get_logger().info(f'消息文本已更新为: {param.value.string_value}')
        
        return result
    
    def timer_callback(self):
        """定时器回调"""
        message = String()
        message.data = self.get_parameter('message_text').get_parameter_value().string_value
        self.publisher.publish(message)
        self.get_logger().info(f'发布消息: "{message.data}"')

def main(args=None):
    rclpy.init(args=args)
    node = DynamicParameterNode()
    
    try:
        rclpy.spin(node)
    except KeyboardInterrupt:
        pass
    finally:
        node.destroy_node()
        rclpy.shutdown()

if __name__ == '__main__':
    main()
```

---

## 七、总结

- Launch文件是ROS2项目管理的核心工具，极大提升了开发效率和项目可维护性。
- 事件处理和条件启动机制让ROS2系统更加灵活、智能。
- Python版本提供了更简洁的语法和更快的开发速度，适合快速原型开发。
- 掌握Launch文件的编写和使用，是迈向ROS2中级开发者的关键一步！

如需补充更多内容或有具体问题，欢迎随时反馈！ 

## 相关可视化

在运行 mimic 节点时，你会看到两只乌龟同步移动：

![mimic](images/mimic.png)

你可以通过 rqt_graph 工具查看节点和话题的关系：

![mimic_graph](images/mimic_graph.png)

如果你使用 rviz 进行可视化，可以看到如下界面：

![turtlesim_rviz](images/turtlesim_rviz.png)

此外，turtlesim_worlds.png 可用于展示多世界仿真场景：

![turtlesim_worlds](images/turtlesim_worlds.png) 