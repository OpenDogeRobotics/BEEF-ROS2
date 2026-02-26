# 第3章：快速体验ROS2（C++）

## 一、前置说明
本教程将使用 C++ 开发 ROS 2 节点，需提前确保已安装 ROS 2（如 Humble、Iron 等版本），并配置好基础开发环境（如 g++、CMake 等）。若未安装，可参考 ROS 2 官方安装文档。

## 1. 创建工作区
工作区是 ROS 2 项目的顶层目录，用于集中管理多个功能包（package）。其核心作用是：  
- 统一组织代码、配置文件和编译产物  
- 通过 colcon 工具批量编译所有包

### 步骤：
```shell
# 进入用户主目录（默认工作区存放位置）
cd ~

# 创建工作区目录结构：ros2_ws（工作区根目录）/ src（源代码目录）
# -p 确保父目录不存在时自动创建
mkdir -p ros2_ws/src
```

### 目录结构说明：
```
~
└── ros2_ws       # 工作区根目录
    └── src       # 所有功能包的源代码存放目录（必须命名为 src）
```

## 2. 创建 ROS 2 功能包
功能包（Package） 是 ROS 2 代码的最小组织单元，包含编译规则、依赖声明、源代码等。一个功能包通常对应一个独立功能（如传感器驱动、控制算法等）。

### 步骤：
```shell
# 进入工作区的 src 目录（所有包必须放在 src 下才能被 colcon 识别）
cd ~/ros2_ws/src

# 创建名为 trd_driver 的功能包：
# --build-type ament_cmake：指定编译类型为 C++（ament_cmake 是 ROS 2 中 C++ 包的标准编译系统）
# --dependencies rclcpp：声明依赖 rclcpp（ROS 2 C++ 核心库，提供节点、通信等基础功能）
ros2 pkg create --build-type ament_cmake trd_driver --dependencies rclcpp
```

### 创建成功验证：
可通过以下命令检查包是否被正确识别：
```shell
ros2 pkg list | grep trd_driver  # 若输出 trd_driver，说明包创建成功
```

### 目录结构说明：
```
~
└── ros2_ws
    └── src
        └── trd_driver          # 功能包根目录
            ├── CMakeLists.txt  # C++ 编译规则（核心文件）
            ├── package.xml     # 包信息（名称、版本、依赖等）
            ├── include/        # 头文件存放目录（C++ 规范）
            └── src/            # 源文件存放目录（C++ 规范）
```

## 3. 创建 HelloWorld 节点（C++）
节点（Node） 是 ROS 2 中执行具体功能的进程，如传感器数据采集、控制指令发布等。一个功能包可包含多个节点。

### 3.1 创建节点文件
在 `~/ros2_ws/src/trd_driver/src/` 目录下创建 `hello_world_node.cpp`：

```cpp
#include "rclcpp/rclcpp.hpp"

int main(int argc, char * argv[])
{
    // 初始化 ROS 2
    rclcpp::init(argc, argv);
    
    // 创建节点（节点名必须唯一）
    auto node = rclcpp::Node::make_shared("hello_world_node");
    
    // 打印日志
    RCLCPP_INFO(node->get_logger(), "Hello World!");
    
    // 保持节点运行
    rclcpp::spin(node);
    
    // 关闭 ROS 2
    rclcpp::shutdown();
    return 0;
}
```

### 3.2 配置编译规则（CMakeLists.txt）
编辑功能包根目录下的 `CMakeLists.txt`（路径：`~/ros2_ws/src/trd_driver/CMakeLists.txt`），替换为以下内容：

```cmake
cmake_minimum_required(VERSION 3.8)
project(trd_driver)

# 查找依赖包
find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)

# 添加可执行文件
add_executable(hello_world_node src/hello_world_node.cpp)
# 链接库
target_link_libraries(hello_world_node ${rclcpp_LIBRARIES})
# 添加依赖
ament_target_dependencies(hello_world_node rclcpp)

# 安装可执行文件
install(TARGETS
  hello_world_node
  DESTINATION lib/${PROJECT_NAME}
)

ament_package()
```

### 3.3 编译节点
```shell
# 返回工作区根目录
cd ~/ros2_ws
# 编译所有包
colcon build
```

编译成功验证：
若编译无报错，工作区根目录会生成 build（编译中间文件）、install（安装产物）、log（日志）三个文件夹。可检查 `install/trd_driver/lib/trd_driver/` 目录，确认是否生成 `hello_world_node` 可执行文件。

### 3.4 运行节点
```shell
# 加载工作区环境
source install/setup.bash
# 运行节点
ros2 run trd_driver hello_world_node
```

预期输出：终端会显示 `[INFO] [hello_world_node]: Hello World!`，表示节点运行成功。

## 4. 扩展：发布者与订阅者（C++）
ROS 2 最核心的功能是节点间通信，发布者（Publisher） 与 订阅者（Subscriber） 是最基础的通信模式（通过「话题（Topic）」传递消息）。

### 4.1 发布者节点（talker_node）
发布者节点会定时向「chatter」话题发布字符串消息。

#### 步骤 1：创建发布者代码
在 `~/ros2_ws/src/trd_driver/src/` 目录下创建 `talker_node.cpp`：

```cpp
#include "rclcpp/rclcpp.hpp"
#include "std_msgs/msg/string.hpp"

using namespace std::chrono_literals;

class Talker : public rclcpp::Node
{
public:
    Talker() : Node("talker"), count_(0)
    {
        // 创建发布者（消息类型为String，话题名为chatter，队列长度10）
        publisher_ = this->create_publisher<std_msgs::msg::String>("chatter", 10);
        // 创建定时器（500ms触发一次）
        timer_ = this->create_wall_timer(
            500ms, std::bind(&Talker::timer_callback, this));
    }

private:
    void timer_callback()
    {
        auto message = std_msgs::msg::String();
        message.data = "Hello, world! " + std::to_string(count_++);
        RCLCPP_INFO(this->get_logger(), "发布: '%s'", message.data.c_str());
        publisher_->publish(message);
    }
    
    rclcpp::TimerBase::SharedPtr timer_;
    rclcpp::Publisher<std_msgs::msg::String>::SharedPtr publisher_;
    size_t count_;
};

int main(int argc, char * argv[])
{
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<Talker>());
    rclcpp::shutdown();
    return 0;
}
```

### 4.2 订阅者节点（listener_node）
订阅者节点会监听「chatter」话题，接收并打印发布者发送的消息。

#### 步骤 1：创建订阅者代码
在 `~/ros2_ws/src/trd_driver/src/` 目录下创建 `listener_node.cpp`：

```cpp
#include "rclcpp/rclcpp.hpp"
#include "std_msgs/msg/string.hpp"

class Listener : public rclcpp::Node
{
public:
    Listener() : Node("listener")
    {
        // 创建订阅者（消息类型为String，话题名为chatter，回调函数）
        subscription_ = this->create_subscription<std_msgs::msg::String>(
            "chatter", 10, std::bind(&Listener::topic_callback, this, std::placeholders::_1));
    }

private:
    void topic_callback(const std_msgs::msg::String::SharedPtr msg) const
    {
        RCLCPP_INFO(this->get_logger(), "收到: '%s'", msg->data.c_str());
    }
    
    rclcpp::Subscription<std_msgs::msg::String>::SharedPtr subscription_;
};

int main(int argc, char * argv[])
{
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<Listener>());
    rclcpp::shutdown();
    return 0;
}
```

### 4.3 更新编译规则（CMakeLists.txt）
修改 `CMakeLists.txt` 添加新节点的编译规则：

```cmake
# 在原有内容后添加：
add_executable(talker_node src/talker_node.cpp)
target_link_libraries(talker_node ${rclcpp_LIBRARIES})
ament_target_dependencies(talker_node rclcpp std_msgs)

add_executable(listener_node src/listener_node.cpp)
target_link_libraries(listener_node ${rclcpp_LIBRARIES})
ament_target_dependencies(listener_node rclcpp std_msgs)

install(TARGETS
  hello_world_node
  talker_node
  listener_node
  DESTINATION lib/${PROJECT_NAME}
)
```

### 4.4 编译并运行发布者-订阅者
#### 步骤 1：编译
```shell
cd ~/ros2_ws
colcon build
```

#### 步骤 2：运行发布者
```shell
source install/setup.bash
ros2 run trd_driver talker_node
```
预期输出：每 500ms 输出一条发布日志，如：
```
[INFO] [talker]: 发布: 'Hello, world! 0'
[INFO] [talker]: 发布: 'Hello, world! 1'
```

#### 步骤 3：运行订阅者
```shell
# 新开终端
source ~/ros2_ws/install/setup.bash
ros2 run trd_driver listener_node
```
预期输出：实时接收发布者消息并打印，如：
```
[INFO] [listener]: 收到: 'Hello, world! 0'
[INFO] [listener]: 收到: 'Hello, world! 1'
```

## 5. 常见问题与注意事项
1. **编译报错**：  
   - 若提示「找不到 rclcpp」：检查是否安装 ROS 2 开发库（`sudo apt install ros-<版本>-rclcpp`）。  
   - 若提示「文件不存在」：检查代码路径是否与 CMakeLists.txt 中 add_executable 声明的路径一致。

2. **运行时报「未找到节点」**：  
   - 确保已执行 `source install/setup.bash`（每次新终端都需执行）。  
   - 检查 `ros2 run` 命令的包名和可执行文件名是否与 CMakeLists.txt 中一致。

3. **节点名称冲突**：  
   - 同一 ROS 网络中，节点名称必须唯一（如两个终端同时运行 hello_world_node 会报错）。

## 总结
本教程通过 C++ 实现了 ROS 2 基础开发流程：从工作区创建、功能包配置，到 HelloWorld 节点及发布者-订阅者通信。核心知识点包括：  
- 工作区与功能包的组织逻辑  
- CMakeLists.txt 编译规则配置  
- 节点初始化、日志输出、话题通信的基本用法

掌握这些内容后，可进一步学习 ROS 2 的服务（Service）、动作（Action）等高级通信模式。
