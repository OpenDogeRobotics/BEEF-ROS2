# 从bag文件中读取数据（Python）

**目标：** 使用Python API从bag文件读取数据到自定义节点中

**教程级别：** 高级

**时间：** 10分钟

## 背景

`rosbag2`不仅提供命令行工具，还提供Python API用于程序化读写bag文件。这允许您在不播放bag的情况下直接读取其内容，适用于数据分析、离线处理等场景。

## 前提条件

- 已安装`rosbag2`软件包
- 完成[基础ROS 2 bag教程](../Beginner-CLI-Tools/Recording-And-Playing-Back-Data/Recording-And-Playing-Back-Data)
- 准备一个测试用的bag文件（如`my_bag`）

## 任务

### 1 创建软件包

设置ROS 2环境后，在工作空间的`src`目录中创建新软件包：

```bash
ros2 pkg create --build-type ament_python --license Apache-2.0 bag_reader_node_py --dependencies rclpy rosbag2_py std_msgs
```

`--dependencies`参数会自动添加必要的依赖项到`package.xml`中。

#### 1.1 更新`package.xml`和`setup.py`

添加基本的软件包信息：

```xml
<description>Python bag阅读教程</description>
<maintainer email="you@email.com">您的姓名</maintainer>
<license>Apache-2.0</license>
```

同时更新`setup.py`：

```python
maintainer='您的姓名',
maintainer_email='you@email.com',
description='Python bag阅读教程',
license='Apache-2.0',
```

### 2 编写Python读取器

在`bag_reader_node_py`目录中创建`simple_bag_reader.py`文件：

```python
import rclpy
from rclpy.executors import ExternalShutdownException
from rclpy.node import Node
import rosbag2_py
from std_msgs.msg import String


class SimpleBagReader(Node):

    def __init__(self):
        super().__init__('simple_bag_reader')
        self.reader = rosbag2_py.SequentialReader()
        storage_options = rosbag2_py.StorageOptions(
            uri='my_bag',
            storage_id='mcap')
        converter_options = rosbag2_py.ConverterOptions('', '')
        self.reader.open(storage_options, converter_options)

        self.publisher = self.create_publisher(String, 'chatter', 10)
        self.timer = self.create_timer(0.1, self.timer_callback)

    def timer_callback(self):
        while self.reader.has_next():
            msg = self.reader.read_next()
            if msg[0] != 'chatter':
                continue
            self.publisher.publish(msg[1])
            self.get_logger().info('Publish serialized data to ' + msg[0])
            break


def main(args=None):
    try:
        with rclpy.init(args=args):
            sbr = SimpleBagReader()
            rclpy.spin(sbr)
    except (KeyboardInterrupt, ExternalShutdownException):
        pass


if __name__ == '__main__':
    main()
```

#### 2.1 代码解析

**核心组件：**
- `SimpleBagReader`类：继承自`Node`，负责读取bag并发布数据
- `rosbag2_py.SequentialReader`：按存储顺序读取bag消息
- `rosbag2_py.StorageOptions`：配置bag存储选项

**工作流程：**
1. 创建`SequentialReader`并打开bag文件
2. 设置发布器和定时器（10Hz）
3. 定时器回调中逐条读取消息
4. 过滤目标主题（`chatter`）
5. 发布消息到ROS主题并记录日志

#### 2.2 添加可执行文件

在`setup.py`中添加入口点：

```python
entry_points={
    'console_scripts': [
        'simple_bag_reader = bag_reader_node_py.simple_bag_reader:main',
    ],
},
```

### 3 构建和运行

构建软件包：

```bash
colcon build --packages-select bag_reader_node_py
```

设置环境：

```bash
source install/setup.bash
```

运行程序：

```bash
ros2 run bag_reader_node_py simple_bag_reader
```

在另一个终端运行listener验证：

```bash
ros2 run demo_nodes_py listener
```

## 总结

本教程展示了如何使用Python API从bag文件读取数据，包括：
- 创建bag读取器
- 消息过滤和发布
- 定时器控制读取频率

## 扩展练习

1. 修改代码以支持命令行参数指定bag文件路径
2. 添加多主题读取功能
3. 实现数据过滤和时间戳控制
4. 添加数据统计和可视化功能

---

# 从节点录制数据包（Python）

**目标：** 使用Python API将数据录制到bag文件中

**教程级别：** 高级

**时间：** 20分钟

## 背景

`rosbag2`的Python API允许您从自定义节点中录制数据到bag文件。这适用于需要同时处理数据和保存数据的场景，如传感器数据处理、算法验证等。

## 前提条件

- 已安装`rosbag2`软件包
- 完成基础ROS 2 bag教程
- 熟悉ROS 2 Python节点开发

## 任务

### 1 创建软件包

在工作空间的`src`目录中创建新软件包：

```bash
ros2 pkg create --build-type ament_python --license Apache-2.0 bag_recorder_nodes_py --dependencies rclpy rosbag2_py example_interfaces std_msgs
```

#### 1.1 更新`package.xml`和`setup.py`

```xml
<description>Python bag writing tutorial</description>
<maintainer email="you@email.com">Your Name</maintainer>
<license>Apache-2.0</license>
```

```python
maintainer='Your Name',
maintainer_email='you@email.com',
description='Python bag writing tutorial',
license='Apache-2.0',
```

### 2 编写Python录制节点

创建`simple_bag_recorder.py`文件：

```python
import rclpy
from rclpy.executors import ExternalShutdownException
from rclpy.node import Node
from rclpy.serialization import serialize_message
from std_msgs.msg import String

import rosbag2_py

class SimpleBagRecorder(Node):
    def __init__(self):
        super().__init__('simple_bag_recorder')
        self.writer = rosbag2_py.SequentialWriter()

        storage_options = rosbag2_py.StorageOptions(
            uri='my_bag',
            storage_id='mcap')
        converter_options = rosbag2_py.ConverterOptions('', '')
        self.writer.open(storage_options, converter_options)

        topic_info = rosbag2_py.TopicMetadata(
            id=0,
            name='chatter',
            type='std_msgs/msg/String',
            serialization_format='cdr')
        self.writer.create_topic(topic_info)

        self.subscription = self.create_subscription(
            String,
            'chatter',
            self.topic_callback,
            10)
        self.subscription

    def topic_callback(self, msg):
        self.writer.write(
            'chatter',
            serialize_message(msg),
            self.get_clock().now().nanoseconds)


def main(args=None):
    try:
        with rclpy.init(args=args):
            sbr = SimpleBagRecorder()
            rclpy.spin(sbr)
    except (KeyboardInterrupt, ExternalShutdownException):
        pass


if __name__ == '__main__':
    main()
```

#### 2.1 代码解析

**关键特性：**
- 使用`rosbag2_py.SequentialWriter`创建bag写入器
- 预先注册主题元数据
- 订阅`chatter`主题并录制接收到的消息
- 使用`serialize_message()`处理消息序列化
- 自动添加时间戳

**工作流程：**
1. 创建writer对象并打开bag文件
2. 注册主题元数据
3. 订阅目标主题
4. 在回调中将序列化消息写入bag

#### 2.2 添加可执行文件

在`setup.py`中添加入口点：

```python
entry_points={
    'console_scripts': [
        'simple_bag_recorder = bag_recorder_nodes_py.simple_bag_recorder:main',
    ],
},
```

### 3 构建和运行

构建软件包：

```bash
colcon build --packages-select bag_recorder_nodes_py
```

设置环境：

```bash
source install/setup.bash
```

运行录制节点：

```bash
ros2 run bag_recorder_nodes_py simple_bag_recorder
```

在另一个终端运行talker：

```bash
ros2 run demo_nodes_py talker
```

停止录制后，播放bag文件：

```bash
ros2 bag play my_bag
```

在第三个终端运行listener验证：

```bash
ros2 run demo_nodes_py listener
```

### 4 录制合成数据

#### 4.1 定时器节点

创建`data_generator_node.py`：

```python
import rclpy
from rclpy.executors import ExternalShutdownException
from rclpy.node import Node
from rclpy.serialization import serialize_message
from example_interfaces.msg import Int32

import rosbag2_py

class DataGeneratorNode(Node):
    def __init__(self):
        super().__init__('data_generator_node')
        self.data = Int32()
        self.data.data = 0
        self.writer = rosbag2_py.SequentialWriter()

        storage_options = rosbag2_py.StorageOptions(
            uri='timed_synthetic_bag',
            storage_id='mcap')
        converter_options = rosbag2_py.ConverterOptions('', '')
        self.writer.open(storage_options, converter_options)

        topic_info = rosbag2_py.TopicMetadata(
            id=0,
            name='synthetic',
            type='example_interfaces/msg/Int32',
            serialization_format='cdr')
        self.writer.create_topic(topic_info)

        self.timer = self.create_timer(1, self.timer_callback)

    def timer_callback(self):
        self.writer.write(
            'synthetic',
            serialize_message(self.data),
            self.get_clock().now().nanoseconds)
        self.data.data += 1


def main(args=None):
    try:
        with rclpy.init(args=args):
            dgn = DataGeneratorNode()
            rclpy.spin(dgn)
    except (KeyboardInterrupt, ExternalShutdownException):
        pass


if __name__ == '__main__':
    main()
```

**特点：**
- 使用定时器生成数据（每秒递增整数）
- 预先注册主题信息
- 直接序列化ROS消息对象

#### 4.2 独立可执行文件

创建`data_generator_executable.py`：

```python
from rclpy.clock import Clock
from rclpy.duration import Duration
from rclpy.serialization import serialize_message
from example_interfaces.msg import Int32

import rosbag2_py


def main(args=None):
    writer = rosbag2_py.SequentialWriter()

    storage_options = rosbag2_py.StorageOptions(
        uri='big_synthetic_bag',
        storage_id='mcap')
    converter_options = rosbag2_py.ConverterOptions('', '')
    writer.open(storage_options, converter_options)

    topic_info = rosbag2_py.TopicMetadata(
        id=0,
        name='synthetic',
        type='example_interfaces/msg/Int32',
        serialization_format='cdr')
    writer.create_topic(topic_info)

    time_stamp = Clock().now()
    for ii in range(0, 100):
        data = Int32()
        data.data = ii
        writer.write(
            'synthetic',
            serialize_message(data),
            time_stamp.nanoseconds)
        time_stamp += Duration(seconds=1)

if __name__ == '__main__':
    main()
```

**特点：**
- 非ROS节点，纯数据生成
- 使用循环快速生成大量数据
- 自定义时间戳控制播放速度

#### 4.3 添加可执行文件

在`setup.py`中添加所有入口点：

```python
entry_points={
    'console_scripts': [
        'simple_bag_recorder = bag_recorder_nodes_py.simple_bag_recorder:main',
        'data_generator_node = bag_recorder_nodes_py.data_generator_node:main',
        'data_generator_executable = bag_recorder_nodes_py.data_generator_executable:main',
    ],
},
```

#### 4.4 测试合成数据

构建并运行定时器节点：

```bash
colcon build --packages-select bag_recorder_nodes_py
source install/setup.bash
ros2 run bag_recorder_nodes_py data_generator_node
```

等待30秒后停止，播放bag：

```bash
ros2 bag play timed_synthetic_bag
```

在另一个终端查看数据：

```bash
ros2 topic echo /synthetic
```

运行独立可执行文件：

```bash
ros2 run bag_recorder_nodes_py data_generator_executable
ros2 bag play big_synthetic_bag
```

## 总结

本教程涵盖了Python bag录制的核心技术：
- 从ROS主题录制数据
- 生成和录制合成数据
- 使用定时器和独立可执行文件
- 处理消息序列化和时间戳

## 扩展练习

1. 添加数据包压缩功能
2. 实现多主题同时录制
3. 添加数据包元数据管理
4. 实现数据包分割和合并功能
5. 添加数据包加密功能 