# 第5章：Launch文件与大型项目管理（C++版）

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

**用法示例（C++）：**
```cpp
void topic_callback(const std_msgs::msg::String::SharedPtr msg) {
    RCLCPP_INFO(this->get_logger(), "收到消息: '%s'", msg->data.c_str());
}
subscription_ = this->create_subscription<std_msgs::msg::String>(
    "chatter", 10, std::bind(&MyNode::topic_callback, this, std::placeholders::_1));
```

---

### 2. 服务回调（Service Callback）

**定义**：当节点作为服务端，收到服务请求时，自动触发回调函数。

**用法示例（C++）：**
```cpp
void add_callback(
    const std::shared_ptr<example_interfaces::srv::AddTwoInts::Request> request,
    std::shared_ptr<example_interfaces::srv::AddTwoInts::Response> response) {
    response->sum = request->a + request->b;
}
service_ = this->create_service<example_interfaces::srv::AddTwoInts>(
    "add_two_ints", std::bind(&MyNode::add_callback, this, std::placeholders::_1, std::placeholders::_2));
```

---

### 3. 动作回调（Action Callback）

**定义**：动作（Action）是一种长时间运行的任务，包含目标（Goal）、反馈（Feedback）、结果（Result）等事件。每种事件都可以注册回调。

**用法示例（C++）：**
```cpp
rclcpp_action::Server<MyAction>::SharedPtr action_server_;
action_server_ = rclcpp_action::create_server<MyAction>(
    this, "do_something",
    std::bind(&MyNode::handle_goal, this, std::placeholders::_1, std::placeholders::_2),
    std::bind(&MyNode::handle_cancel, this, std::placeholders::_1),
    std::bind(&MyNode::handle_accepted, this, std::placeholders::_1));
```

---

### 4. 定时器回调（Timer Callback）

**定义**：定时器用于周期性地执行某个函数。

**用法示例（C++）：**
```cpp
timer_ = this->create_wall_timer(
    std::chrono::milliseconds(500),
    std::bind(&MyNode::timer_callback, this));
```

---

### 5. 守护条件（Guard Condition）

**定义**：守护条件是一种特殊的事件触发器，常用于唤醒等待中的线程或触发状态机转换。

**用法场景**：  
- 多线程同步
- 状态切换
- 复杂事件组合

**用法示例（C++）：**
```cpp
rclcpp::GuardCondition::SharedPtr guard_condition =
    std::make_shared<rclcpp::GuardCondition>();
guard_condition->trigger(); // 主动触发事件
```

---

### 6. 节点生命周期事件（Lifecycle Events）

**定义**：ROS2支持节点生命周期管理，节点可以处于不同的状态（如未配置、已配置、激活、非激活等），每个状态切换都可以注册回调。

**用法示例（C++）：**
```cpp
rclcpp_lifecycle::LifecycleNode::SharedPtr node = ...;
node->register_on_activate(
    std::bind(&MyNode::on_activate, this));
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

```cpp
bool enable_feature = this->declare_parameter("enable_feature", false);
if (enable_feature) {
    // 启动特定功能
}
```

### 2. 状态检查

节点可以在运行时检查外部状态，根据状态决定是否执行特定操作：

```cpp
if (this->some_status == "ready") {
    // 执行操作
}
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
            package='demo_nodes_cpp',
            executable='talker',
            condition=IfCondition(LaunchConfiguration('enable_talker'))
        ),
    ])
```

通过设置`enable_talker`参数，可以灵活控制节点是否启动。

---

## 四、完整事件处理示例

下面给出一个**完整的事件处理示例**，涵盖消息回调、服务回调和定时器回调，帮助你全面理解ROS2事件处理的实际用法。

### 示例：综合事件处理节点（C++）

假设文件名为：`src/cpp_interface_demo/src/event_demo_node.cpp`

```cpp
#include "rclcpp/rclcpp.hpp"
#include "std_msgs/msg/string.hpp"
#include "example_interfaces/srv/add_two_ints.hpp"

using std::placeholders::_1;
using std::placeholders::_2;

class EventDemoNode : public rclcpp::Node
{
public:
    EventDemoNode() : Node("event_demo_node")
    {
        // 订阅话题
        subscription_ = this->create_subscription<std_msgs::msg::String>(
            "chatter", 10, std::bind(&EventDemoNode::topic_callback, this, _1));

        // 创建服务
        service_ = this->create_service<example_interfaces::srv::AddTwoInts>(
            "add_two_ints", std::bind(&EventDemoNode::add_callback, this, _1, _2));

        // 定时器，每秒触发一次
        timer_ = this->create_wall_timer(
            std::chrono::seconds(1),
            std::bind(&EventDemoNode::timer_callback, this));

        // 创建发布者
        publisher_ = this->create_publisher<std_msgs::msg::String>("chatter", 10);

        RCLCPP_INFO(this->get_logger(), "事件处理节点已启动。");
    }

private:
    // 消息回调
    void topic_callback(const std_msgs::msg::String::SharedPtr msg)
    {
        RCLCPP_INFO(this->get_logger(), "收到消息: '%s'", msg->data.c_str());
    }

    // 服务回调
    void add_callback(
        const std::shared_ptr<example_interfaces::srv::AddTwoInts::Request> request,
        std::shared_ptr<example_interfaces::srv::AddTwoInts::Response> response)
    {
        response->sum = request->a + request->b;
        RCLCPP_INFO(this->get_logger(), "服务请求: %ld + %ld = %ld", request->a, request->b, response->sum);
    }

    // 定时器回调
    void timer_callback()
    {
        auto message = std_msgs::msg::String();
        message.data = "定时发布消息";
        publisher_->publish(message);
        RCLCPP_INFO(this->get_logger(), "定时器发布: '%s'", message.data.c_str());
    }

    rclcpp::Subscription<std_msgs::msg::String>::SharedPtr subscription_;
    rclcpp::Service<example_interfaces::srv::AddTwoInts>::SharedPtr service_;
    rclcpp::TimerBase::SharedPtr timer_;
    rclcpp::Publisher<std_msgs::msg::String>::SharedPtr publisher_;
};

int main(int argc, char * argv[])
{
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<EventDemoNode>());
    rclcpp::shutdown();
    return 0;
}
```

#### CMakeLists.txt 添加

在`cpp_interface_demo/CMakeLists.txt`中添加：

```cmake
add_executable(event_demo_node src/event_demo_node.cpp)
ament_target_dependencies(event_demo_node rclcpp std_msgs example_interfaces)
install(TARGETS event_demo_node DESTINATION lib/${PROJECT_NAME})
```

#### 启动节点

编译后，运行：

```bash
ros2 run cpp_interface_demo event_demo_node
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
            package='cpp_interface_demo',
            executable='event_demo_node',
            name='event_demo_node',
            output='screen'
        ),
        Node(
            package='demo_nodes_cpp',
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
        default_value='1000',
        description='定时器周期（毫秒）'
    )

    return LaunchDescription([
        enable_timer_arg,
        timer_period_arg,
        Node(
            package='cpp_interface_demo',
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
            package='demo_nodes_cpp',
            executable='talker',
            name='talker_node',
            condition=IfCondition(LaunchConfiguration('enable_talker')),
            output='screen'
        ),
        
        # 条件启动listener节点
        Node(
            package='demo_nodes_cpp',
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
ros2 launch cpp_interface_demo event_demo_launch.py

# 带参数启动
ros2 launch cpp_interface_demo parameterized_launch.py enable_timer:=false timer_period:=2000

# 条件启动
ros2 launch cpp_interface_demo conditional_launch.py enable_talker:=false
```

---

## 相关可视化

在运行 mimic 节点时，你会看到两只乌龟同步移动：

![mimic](images/mimic.png)

你可以通过 rqt_graph 工具查看节点和话题的关系：

![mimic_graph](images/mimic_graph.png)

如果你使用 rviz 进行可视化，可以看到如下界面：

![turtlesim_rviz](images/turtlesim_rviz.png)

此外，turtlesim_worlds.png 可用于展示多世界仿真场景：

![turtlesim_worlds](images/turtlesim_worlds.png)

---

## 六、总结

- Launch文件是ROS2项目管理的核心工具，极大提升了开发效率和项目可维护性。
- 事件处理和条件启动机制让ROS2系统更加灵活、智能。
- C++版本提供了更接近底层的控制能力，适合性能要求较高的应用场景。
- 掌握Launch文件的编写和使用，是迈向ROS2中级开发者的关键一步！

如需补充更多内容或有具体问题，欢迎随时反馈！ 