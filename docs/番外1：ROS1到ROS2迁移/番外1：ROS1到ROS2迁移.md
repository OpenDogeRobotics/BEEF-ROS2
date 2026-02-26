# ROS1到ROS2迁移指南

## 概述

本指南将帮助您将ROS1包迁移到ROS2。迁移过程涉及多个方面，包括构建系统、代码、启动文件等。我们将从最简单的示例开始，逐步深入。

## 构建系统迁移

### 从catkin到colcon

ROS2使用`colcon`替代`catkin_make`作为构建工具：

```bash
# ROS1
catkin_make

# ROS2
colcon build
```

### 工作空间结构

```bash
# 创建工作空间
mkdir -p ~/ros2_ws/src
cd ~/ros2_ws

# 构建
colcon build

# 设置环境
source install/setup.bash
```

## C++包迁移

### 1. 更新package.xml

**ROS1版本：**
```xml
<buildtool_depend>catkin</buildtool_depend>
<depend>roscpp</depend>
<depend>std_msgs</depend>
```

**ROS2版本：**
```xml
<buildtool_depend>ament_cmake</buildtool_depend>
<depend>rclcpp</depend>
<depend>std_msgs</depend>

<export>
  <build_type>ament_cmake</build_type>
</export>
```

### 2. 更新CMakeLists.txt

**ROS1版本：**
```cmake
cmake_minimum_required(VERSION 3.0.2)
project(my_package)

find_package(catkin REQUIRED COMPONENTS
  roscpp
  std_msgs
)

catkin_package(
  INCLUDE_DIRS include
  LIBRARIES my_library
  CATKIN_DEPENDS roscpp std_msgs
)

include_directories(
  include
  ${catkin_INCLUDE_DIRS}
)

add_executable(talker src/talker.cpp)
target_link_libraries(talker ${catkin_LIBRARIES})
```

**ROS2版本：**
```cmake
cmake_minimum_required(VERSION 3.8)
project(my_package)

find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(std_msgs REQUIRED)

add_executable(talker src/talker.cpp)
ament_target_dependencies(talker rclcpp std_msgs)

install(TARGETS
  talker
  DESTINATION lib/${PROJECT_NAME}
)

ament_package()
```

### 3. 代码迁移示例

**ROS1版本：**
```cpp
#include "ros/ros.h"
#include "std_msgs/String.h"

int main(int argc, char **argv)
{
  ros::init(argc, argv, "talker");
  ros::NodeHandle n;
  ros::Publisher chatter_pub = n.advertise<std_msgs::String>("chatter", 1000);
  ros::Rate loop_rate(10);

  while (ros::ok())
  {
    std_msgs::String msg;
    msg.data = "hello world";
    chatter_pub.publish(msg);
    ros::spinOnce();
    loop_rate.sleep();
  }
  return 0;
}
```

**ROS2版本：**
```cpp
#include "rclcpp/rclcpp.hpp"
#include "std_msgs/msg/string.hpp"

using namespace std::chrono_literals;

class Talker : public rclcpp::Node
{
public:
  Talker() : Node("talker"), count_(0)
  {
    publisher_ = this->create_publisher<std_msgs::msg::String>("chatter", 10);
    timer_ = this->create_wall_timer(
      500ms, std::bind(&Talker::timer_callback, this));
  }

private:
  void timer_callback()
  {
    auto message = std_msgs::msg::String();
    message.data = "Hello, world! " + std::to_string(count_++);
    RCLCPP_INFO(this->get_logger(), "Publishing: '%s'", message.data.c_str());
    publisher_->publish(message);
  }
  rclcpp::Publisher<std_msgs::msg::String>::SharedPtr publisher_;
  rclcpp::TimerBase::SharedPtr timer_;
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

## Python包迁移

### 1. 更新package.xml

**ROS1版本：**
```xml
<buildtool_depend>catkin</buildtool_depend>
<depend>rospy</depend>
<depend>std_msgs</depend>
```

**ROS2版本：**
```xml
<depend>rclpy</depend>
<depend>std_msgs</depend>

<export>
  <build_type>ament_python</build_type>
</export>
```

### 2. 删除CMakeLists.txt

Python包在ROS2中不需要CMakeLists.txt文件。

### 3. 更新setup.py

**ROS1版本：**
```python
from setuptools import setup
from catkin_pkg.python_setup import generate_distutils_setup

setup_args = generate_distutils_setup(
    packages=['my_package'],
    package_dir={'': 'src'}
)

setup(**setup_args)
```

**ROS2版本：**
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
    description='TODO: Package description',
    license='TODO: License declaration',
    tests_require=['pytest'],
    entry_points={
        'console_scripts': [
            'talker = my_package.talker:main',
        ],
    },
)
```

### 4. 代码迁移示例

**ROS1版本：**
```python
#!/usr/bin/env python
import rospy
from std_msgs.msg import String

def talker():
    pub = rospy.Publisher('chatter', String, queue_size=10)
    rospy.init_node('talker', anonymous=True)
    rate = rospy.Rate(10)
    while not rospy.is_shutdown():
        hello_str = "hello world %s" % rospy.get_time()
        rospy.loginfo(hello_str)
        pub.publish(hello_str)
        rate.sleep()

if __name__ == '__main__':
    try:
        talker()
    except rospy.ROSInterruptException:
        pass
```

**ROS2版本：**
```python
#!/usr/bin/env python3
import rclpy
from rclpy.node import Node
from std_msgs.msg import String

class Talker(Node):
    def __init__(self):
        super().__init__('talker')
        self.publisher_ = self.create_publisher(String, 'chatter', 10)
        timer_period = 0.5  # seconds
        self.timer = self.create_timer(timer_period, self.timer_callback)
        self.i = 0

    def timer_callback(self):
        msg = String()
        msg.data = 'Hello World: %d' % self.i
        self.publisher_.publish(msg)
        self.get_logger().info('Publishing: "%s"' % msg.data)
        self.i += 1

def main(args=None):
    rclpy.init(args=args)
    talker = Talker()
    rclpy.spin(talker)
    talker.destroy_node()
    rclpy.shutdown()

if __name__ == '__main__':
    main()
```

## 启动文件迁移

### XML启动文件

**ROS1版本：**
```xml
<launch>
  <node name="talker" pkg="my_package" type="talker" output="screen"/>
  <node name="listener" pkg="my_package" type="listener" output="screen"/>
</launch>
```

**ROS2版本：**
```xml
<launch>
  <node pkg="my_package" exec="talker" name="talker" output="screen"/>
  <node pkg="my_package" exec="listener" name="listener" output="screen"/>
</launch>
```

### Python启动文件

**ROS2 Python启动文件：**
```python
from launch import LaunchDescription
from launch_ros.actions import Node

def generate_launch_description():
    return LaunchDescription([
        Node(
            package='my_package',
            executable='talker',
            name='talker',
            output='screen'
        ),
        Node(
            package='my_package',
            executable='listener',
            name='listener',
            output='screen'
        )
    ])
```

### 参数设置

**ROS1版本：**
```xml
<launch>
  <param name="my_param" value="42"/>
  <node name="talker" pkg="my_package" type="talker">
    <param name="node_param" value="hello"/>
  </node>
</launch>
```

**ROS2版本：**
```xml
<launch>
  <node pkg="my_package" exec="talker" name="talker">
    <param name="my_param" value="42"/>
    <param name="node_param" value="hello"/>
  </node>
</launch>
```

## 接口迁移

### 消息定义

消息定义基本保持不变，但需要更新package.xml：

```xml
<buildtool_depend>rosidl_default_generators</buildtool_depend>
<exec_depend>rosidl_default_runtime</exec_depend>
<member_of_group>rosidl_interface_packages</member_of_group>
```

### CMakeLists.txt更新

**ROS1版本：**
```cmake
add_message_files(FILES MyMessage.msg)
generate_messages(DEPENDENCIES std_msgs)
```

**ROS2版本：**
```cmake
rosidl_generate_interfaces(${PROJECT_NAME}
  "msg/MyMessage.msg"
  DEPENDENCIES std_msgs
)
```

## 参数迁移

### 参数声明

**ROS1版本：**
```cpp
ros::NodeHandle nh;
int param_value;
nh.getParam("my_param", param_value);
```

**ROS2版本：**
```cpp
this->declare_parameter("my_param", 42);
int param_value = this->get_parameter("my_param").as_int();
```

### 参数文件

**ROS1版本：**
```yaml
my_param: 42
node_param: "hello"
```

**ROS2版本：**
```yaml
/my_package:
  ros__parameters:
    my_param: 42
    node_param: "hello"
```

## 脚本迁移

### 启动脚本

**ROS1版本：**
```bash
#!/bin/bash
roslaunch my_package my_launch.launch
```

**ROS2版本：**
```bash
#!/bin/bash
ros2 launch my_package my_launch.py
```

### 构建脚本

**ROS1版本：**
```bash
#!/bin/bash
catkin_make
source devel/setup.bash
```

**ROS2版本：**
```bash
#!/bin/bash
colcon build
source install/setup.bash
```

## 官方迁移示例

### 完整C++包迁移示例

创建一个简单的talker/listener包：

1. **创建包结构：**
```bash
mkdir -p ~/ros2_ws/src/my_cpp_package
cd ~/ros2_ws/src/my_cpp_package
```

2. **package.xml：**
```xml
<?xml version="1.0"?>
<?xml-model href="http://download.ros.org/schema/package_format3.xsd" schematypens="http://www.w3.org/2001/XMLSchema"?>
<package format="3">
  <name>my_cpp_package</name>
  <version>0.0.0</version>
  <description>Example C++ package</description>
  <maintainer email="your_email@example.com">Your Name</maintainer>
  <license>Apache License 2.0</license>

  <buildtool_depend>ament_cmake</buildtool_depend>
  <depend>rclcpp</depend>
  <depend>std_msgs</depend>

  <export>
    <build_type>ament_cmake</build_type>
  </export>
</package>
```

3. **CMakeLists.txt：**
```cmake
cmake_minimum_required(VERSION 3.8)
project(my_cpp_package)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(std_msgs REQUIRED)

add_executable(talker src/talker.cpp)
ament_target_dependencies(talker rclcpp std_msgs)

add_executable(listener src/listener.cpp)
ament_target_dependencies(listener rclcpp std_msgs)

install(TARGETS
  talker
  listener
  DESTINATION lib/${PROJECT_NAME}
)

ament_package()
```

4. **src/talker.cpp：**
```cpp
#include "rclcpp/rclcpp.hpp"
#include "std_msgs/msg/string.hpp"

using namespace std::chrono_literals;

class Talker : public rclcpp::Node
{
public:
  Talker() : Node("talker"), count_(0)
  {
    publisher_ = this->create_publisher<std_msgs::msg::String>("chatter", 10);
    timer_ = this->create_wall_timer(
      500ms, std::bind(&Talker::timer_callback, this));
  }

private:
  void timer_callback()
  {
    auto message = std_msgs::msg::String();
    message.data = "Hello, world! " + std::to_string(count_++);
    RCLCPP_INFO(this->get_logger(), "Publishing: '%s'", message.data.c_str());
    publisher_->publish(message);
  }
  rclcpp::Publisher<std_msgs::msg::String>::SharedPtr publisher_;
  rclcpp::TimerBase::SharedPtr timer_;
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

5. **src/listener.cpp：**
```cpp
#include "rclcpp/rclcpp.hpp"
#include "std_msgs/msg/string.hpp"

class Listener : public rclcpp::Node
{
public:
  Listener() : Node("listener")
  {
    subscription_ = this->create_subscription<std_msgs::msg::String>(
      "chatter", 10, std::bind(&Listener::topic_callback, this, std::placeholders::_1));
  }

private:
  void topic_callback(const std_msgs::msg::String::SharedPtr msg) const
  {
    RCLCPP_INFO(this->get_logger(), "I heard: '%s'", msg->data.c_str());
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

6. **launch/talker_listener.launch.py：**
```python
from launch import LaunchDescription
from launch_ros.actions import Node

def generate_launch_description():
    return LaunchDescription([
        Node(
            package='my_cpp_package',
            executable='talker',
            name='talker',
            output='screen'
        ),
        Node(
            package='my_cpp_package',
            executable='listener',
            name='listener',
            output='screen'
        )
    ])
```

### 完整Python包迁移示例

1. **package.xml：**
```xml
<?xml version="1.0"?>
<?xml-model href="http://download.ros.org/schema/package_format3.xsd" schematypens="http://www.w3.org/2001/XMLSchema"?>
<package format="3">
  <name>my_python_package</name>
  <version>0.0.0</version>
  <description>Example Python package</description>
  <maintainer email="your_email@example.com">Your Name</maintainer>
  <license>Apache License 2.0</license>

  <depend>rclpy</depend>
  <depend>std_msgs</depend>

  <export>
    <build_type>ament_python</build_type>
  </export>
</package>
```

2. **setup.py：**
```python
from setuptools import setup

package_name = 'my_python_package'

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
    maintainer='Your Name',
    maintainer_email='your_email@example.com',
    description='Example Python package',
    license='Apache License 2.0',
    tests_require=['pytest'],
    entry_points={
        'console_scripts': [
            'talker = my_python_package.talker:main',
            'listener = my_python_package.listener:main',
        ],
    },
)
```

3. **my_python_package/talker.py：**
```python
#!/usr/bin/env python3
import rclpy
from rclpy.node import Node
from std_msgs.msg import String

class Talker(Node):
    def __init__(self):
        super().__init__('talker')
        self.publisher_ = self.create_publisher(String, 'chatter', 10)
        timer_period = 0.5  # seconds
        self.timer = self.create_timer(timer_period, self.timer_callback)
        self.i = 0

    def timer_callback(self):
        msg = String()
        msg.data = 'Hello World: %d' % self.i
        self.publisher_.publish(msg)
        self.get_logger().info('Publishing: "%s"' % msg.data)
        self.i += 1

def main(args=None):
    rclpy.init(args=args)
    talker = Talker()
    rclpy.spin(talker)
    talker.destroy_node()
    rclpy.shutdown()

if __name__ == '__main__':
    main()
```

4. **my_python_package/listener.py：**
```python
#!/usr/bin/env python3
import rclpy
from rclpy.node import Node
from std_msgs.msg import String

class Listener(Node):
    def __init__(self):
        super().__init__('listener')
        self.subscription = self.create_subscription(
            String,
            'chatter',
            self.listener_callback,
            10)
        self.subscription  # prevent unused variable warning

    def listener_callback(self, msg):
        self.get_logger().info('I heard: "%s"' % msg.data)

def main(args=None):
    rclpy.init(args=args)
    listener = Listener()
    rclpy.spin(listener)
    listener.destroy_node()
    rclpy.shutdown()

if __name__ == '__main__':
    main()
```

### 测试迁移后的包

```bash
# 构建包
cd ~/ros2_ws
colcon build

# 设置环境
source install/setup.bash

# 运行节点
ros2 run my_cpp_package talker
# 在另一个终端
ros2 run my_cpp_package listener

# 或使用启动文件
ros2 launch my_cpp_package talker_listener.launch.py
```

## 总结

迁移到ROS2的主要步骤：

1. **构建系统**：从catkin迁移到colcon
2. **依赖**：从roscpp/rospy迁移到rclcpp/rclpy
3. **代码结构**：更新节点类和API调用
4. **启动文件**：从XML迁移到Python或更新XML语法
5. **参数**：使用新的参数系统
6. **接口**：更新消息生成配置

记住，迁移是一个渐进的过程，建议先迁移简单的包，然后逐步处理复杂的依赖关系。
