# 从bag文件读取数据(C++)

**目标:** 使用C++ API从bag文件读取数据到自定义节点中

**教程级别:** 高级

**时间:** 10分钟

## 背景

`rosbag2`不仅提供命令行工具，还提供C++ API用于程序化读写bag文件。这允许您在不播放bag的情况下直接读取其内容，适用于数据分析、离线处理等场景。

## 先决条件

- 已安装`rosbag2`软件包
- 完成[基础ROS 2 bag教程](../Beginner-CLI-Tools/Recording-And-Playing-Back-Data/Recording-And-Playing-Back-Data)
- 准备一个测试用的bag文件（如`subset` bag）

## 任务

### 1 创建软件包

设置ROS 2环境后，在工作空间的`src`目录中创建新软件包：

```bash
ros2 pkg create --build-type ament_cmake --license Apache-2.0 bag_reading_cpp --dependencies rclcpp rosbag2_transport turtlesim_msgs
```

`--dependencies`参数会自动添加必要的依赖项到`package.xml`和`CMakeLists.txt`中。

#### 1.1 更新`package.xml`

添加基本的软件包信息：

```xml
<description>C++ bag reading tutorial</description>
<maintainer email="you@email.com">Your Name</maintainer>
<license>Apache-2.0</license>
```

### 2 编写C++读取器

在`src`目录中创建`simple_bag_reader.cpp`文件：

```cpp
#include <chrono>
#include <functional>
#include <iostream>
#include <memory>
#include <string>

#include "rclcpp/rclcpp.hpp"
#include "rclcpp/serialization.hpp"
#include "rosbag2_transport/reader_writer_factory.hpp"
#include "turtlesim_msgs/msg/pose.hpp"

using namespace std::chrono_literals;

class PlaybackNode : public rclcpp::Node
{
  public:
    PlaybackNode(const std::string & bag_filename)
    : Node("playback_node")
    {
      publisher_ = this->create_publisher<turtlesim_msgs::msg::Pose>("/turtle1/pose", 10);

      timer_ = this->create_wall_timer(100ms,
          [this](){return this->timer_callback();}
      );

      rosbag2_storage::StorageOptions storage_options;
      storage_options.uri = bag_filename;
      reader_ = rosbag2_transport::ReaderWriterFactory::make_reader(storage_options);
      reader_->open(storage_options);
    }

  private:
    void timer_callback()
    {
      while (reader_->has_next()) {
        rosbag2_storage::SerializedBagMessageSharedPtr msg = reader_->read_next();

        if (msg->topic_name != "/turtle1/pose") {
          continue;
        }

        rclcpp::SerializedMessage serialized_msg(*msg->serialized_data);
        turtlesim_msgs::msg::Pose::SharedPtr ros_msg = std::make_shared<turtlesim_msgs::msg::Pose>();

        serialization_.deserialize_message(&serialized_msg, ros_msg.get());

        publisher_->publish(*ros_msg);
        std::cout << '(' << ros_msg->x << ", " << ros_msg->y << ")\n";

        break;
      }
    }

    rclcpp::TimerBase::SharedPtr timer_;
    rclcpp::Publisher<turtlesim_msgs::msg::Pose>::SharedPtr publisher_;

    rclcpp::Serialization<turtlesim_msgs::msg::Pose> serialization_;
    std::unique_ptr<rosbag2_cpp::Reader> reader_;
};

int main(int argc, char ** argv)
{
  if (argc != 2) {
    std::cerr << "Usage: " << argv[0] << " <bag>" << std::endl;
    return 1;
  }

  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<PlaybackNode>(argv[1]));
  rclcpp::shutdown();

  return 0;
}
```

#### 2.1 代码解析

**核心组件：**
- `PlaybackNode`类：继承自`rclcpp::Node`，负责读取bag并发布数据
- `rosbag2_transport::ReaderWriterFactory`：创建bag读取器
- `rclcpp::Serialization`：处理消息序列化/反序列化

**工作流程：**
1. 构造函数中初始化发布器和定时器（10Hz）
2. 打开指定的bag文件
3. 定时器回调中逐条读取消息
4. 过滤目标主题（`/turtle1/pose`）
5. 反序列化消息并发布到ROS主题
6. 打印坐标信息到控制台

#### 2.2 添加可执行文件

在`CMakeLists.txt`中添加：

```cmake
add_executable(simple_bag_reader src/simple_bag_reader.cpp)
target_link_libraries(simple_bag_reader PUBLIC rclcpp::rclcpp rosbag2_transport::rosbag2_transport ${turtlesim_msgs_TARGETS})

install(TARGETS
  simple_bag_reader
  DESTINATION lib/${PROJECT_NAME}
)
```

### 3 构建和运行

构建软件包：

```bash
colcon build --packages-select bag_reading_cpp
```

设置环境：

```bash
source install/setup.bash
```

运行程序（替换为您的bag文件路径）：

```bash
ros2 run bag_reading_cpp simple_bag_reader /path/to/subset
```

您将看到乌龟的坐标信息打印到控制台。

## 总结

本教程展示了如何使用C++ API从bag文件读取数据，包括：
- 创建bag读取器
- 消息序列化处理
- 定时发布数据

## 扩展练习

1. 修改代码以读取不同类型的消息
2. 添加时间戳过滤功能
3. 实现多主题同时读取
4. 添加数据统计和报告功能

---

# 从节点录制数据包(C++)

**目标:** 使用C++ API将数据录制到bag文件中

**教程级别:** 高级

**时间:** 20分钟

## 背景

`rosbag2`的C++ API允许您从自定义节点中录制数据到bag文件。这适用于需要同时处理数据和保存数据的场景，如传感器数据处理、算法验证等。

## 前提条件

- 已安装`rosbag2`软件包
- 完成基础ROS 2 bag教程
- 熟悉ROS 2节点开发

## 任务

### 1 创建软件包

在工作空间的`src`目录中创建新软件包：

```bash
ros2 pkg create --build-type ament_cmake --license Apache-2.0 bag_recorder_nodes --dependencies example_interfaces rclcpp rosbag2_cpp std_msgs
```

#### 1.1 更新`package.xml`

```xml
<description>C++ bag writing tutorial</description>
<maintainer email="you@email.com">Your Name</maintainer>
<license>Apache-2.0</license>
```

### 2 编写C++录制节点

创建`simple_bag_recorder.cpp`文件：

```cpp
#include <rclcpp/rclcpp.hpp>
#include <std_msgs/msg/string.hpp>

#include <rosbag2_cpp/writer.hpp>

class SimpleBagRecorder : public rclcpp::Node
{
public:
  SimpleBagRecorder()
  : Node("simple_bag_recorder")
  {
    writer_ = std::make_unique<rosbag2_cpp::Writer>();

    writer_->open("my_bag");

    auto subscription_callback_lambda = [this](std::shared_ptr<rclcpp::SerializedMessage> msg){
      rclcpp::Time time_stamp = this->now();

      writer_->write(msg, "chatter", "std_msgs/msg/String", time_stamp);
    };

    subscription_ = create_subscription<std_msgs/msg::String>(
      "chatter", 10, subscription_callback_lambda);
  }

private:

  rclcpp::Subscription<std_msgs/msg::String>::SharedPtr subscription_;
  std::unique_ptr<rosbag2_cpp::Writer> writer_;
};

int main(int argc, char * argv[])
{
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<SimpleBagRecorder>());
  rclcpp::shutdown();
  return 0;
}
```

#### 2.1 代码解析

**关键特性：**
- 使用`rosbag2_cpp::Writer`创建bag写入器
- 订阅`chatter`主题并录制接收到的消息
- 使用序列化消息避免重复序列化
- 自动添加时间戳

**工作流程：**
1. 创建writer对象并打开bag文件
2. 订阅目标主题
3. 在回调中将消息写入bag
4. 指定主题名称和消息类型

#### 2.2 添加可执行文件

在`CMakeLists.txt`中设置C++17标准并添加：

```cmake
# Default to C++17
if(NOT CMAKE_CXX_STANDARD)
  set(CMAKE_CXX_STANDARD 17)
endif()

add_executable(simple_bag_recorder src/simple_bag_recorder.cpp)
target_link_libraries(simple_bag_recorder rclcpp::rclcpp rosbag2_cpp::rosbag2_cpp ${std_msgs_TARGETS})

install(TARGETS
  simple_bag_recorder
  DESTINATION lib/${PROJECT_NAME}
)
```

### 3 构建和运行

构建软件包：

```bash
colcon build --packages-select bag_recorder_nodes
```

设置环境：

```bash
source install/setup.bash
```

运行录制节点：

```bash
ros2 run bag_recorder_nodes simple_bag_recorder
```

在另一个终端运行talker：

```bash
ros2 run demo_nodes_cpp talker
```

停止录制后，播放bag文件：

```bash
ros2 bag play my_bag
```

在第三个终端运行listener验证：

```bash
ros2 run demo_nodes_cpp listener
```

### 4 录制合成数据

#### 4.1 定时器节点

创建`data_generator_node.cpp`：

```cpp
#include <chrono>

#include <example_interfaces/msg/int32.hpp>
#include <rclcpp/rclcpp.hpp>

#include <rosbag2_cpp/writer.hpp>

using namespace std::chrono_literals;

class DataGenerator : public rclcpp::Node
{
public:
  DataGenerator()
  : Node("data_generator")
  {
    data_.data = 0;
    writer_ = std::make_unique<rosbag2_cpp::Writer>();

    writer_->open("timed_synthetic_bag");

    writer_->create_topic(
    {
      0u,
      "synthetic",
      "example_interfaces/msg/Int32",
      rmw_get_serialization_format(),
      {},
      "",
    });

    auto timer_callback_lambda = [this](){return this->timer_callback();};
    timer_ = create_wall_timer(1s, timer_callback_lambda);
  }

private:
  void timer_callback()
  {
    writer_->write(data_, "synthetic", now());

    ++data_.data;
  }

  rclcpp::TimerBase::SharedPtr timer_;
  std::unique_ptr<rosbag2_cpp::Writer> writer_;
  example_interfaces::msg::Int32 data_;
};

int main(int argc, char * argv[])
{
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<DataGenerator>());
  rclcpp::shutdown();
  return 0;
}
```

**特点：**
- 使用定时器生成数据（每秒递增整数）
- 预先注册主题信息
- 直接写入ROS消息对象

#### 4.2 独立可执行文件

创建`data_generator_executable.cpp`：

```cpp
#include <chrono>

#include <rclcpp/rclcpp.hpp>  // For rclcpp::Clock, rclcpp::Duration and rclcpp::Time
#include <example_interfaces/msg/int32.hpp>

#include <rosbag2_cpp/writer.hpp>
#include <rosbag2_cpp/writers/sequential_writer.hpp>
#include <rosbag2_storage/serialized_bag_message.hpp>

using namespace std::chrono_literals;

int main(int, char**)
{
  example_interfaces::msg::Int32 data;
  data.data = 0;
  std::unique_ptr<rosbag2_cpp::Writer> writer_ = std::make_unique<rosbag2_cpp::Writer>();

  writer_->open("big_synthetic_bag");

  writer_->create_topic(
  {
    0u,
    "synthetic",
    "example_interfaces/msg/Int32",
    rmw_get_serialization_format(),
    {},
    "",
  });

  rclcpp::Clock clock;
  rclcpp::Time time_stamp = clock.now();
  for (int32_t ii = 0; ii < 100; ++ii) {
    writer_->write(data, "synthetic", time_stamp);
    ++data.data;
    time_stamp += rclcpp::Duration(1s);
  }

  return 0;
}
```

**特点：**
- 非ROS节点，纯数据生成
- 使用循环快速生成大量数据
- 自定义时间戳控制播放速度

#### 4.3 添加可执行文件

在`CMakeLists.txt`中添加：

```cmake
add_executable(data_generator_node src/data_generator_node.cpp)
target_link_libraries(data_generator_node PUBLIC rclcpp::rclcpp rosbag2_cpp::rosbag2_cpp ${example_interfaces_TARGETS})

install(TARGETS
  data_generator_node
  DESTINATION lib/${PROJECT_NAME}
)

add_executable(data_generator_executable src/data_generator_executable.cpp)
target_link_libraries(data_generator_executable PUBLIC rclcpp::rclcpp rosbag2_cpp::rosbag2_cpp ${example_interfaces_TARGETS})

install(TARGETS
  data_generator_executable
  DESTINATION lib/${PROJECT_NAME}
)
```

#### 4.4 测试合成数据

构建并运行定时器节点：

```bash
colcon build --packages-select bag_recorder_nodes
source install/setup.bash
ros2 run bag_recorder_nodes data_generator_node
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
ros2 run bag_recorder_nodes data_generator_executable
ros2 bag play big_synthetic_bag
```

## 总结

本教程涵盖了C++ bag录制的核心技术：
- 从ROS主题录制数据
- 生成和录制合成数据
- 使用定时器和独立可执行文件
- 处理消息序列化和时间戳

## 扩展练习

1. 添加数据包压缩功能
2. 实现多主题同时录制
3. 添加数据包元数据管理
4. 实现数据包分割和合并功能 