# 第4章：接口通信实战（Python版）

## 复习
上节课我们通过小海龟示例理解了ROS2的核心概念（节点、话题、服务、参数等），并手动操作了节点间的通信。本章将深入实战：通过Python代码实现自定义接口通信，包括消息、话题、服务的自定义与调用，以及动作服务器、节点组合等进阶内容。掌握这些后，你将能独立编写ROS2应用程序。

## 自定义接口基础
ROS2的接口（消息、服务、动作）是节点间通信的"协议"。除了系统自带的接口（如`geometry_msgs/Twist`），我们还可以根据需求自定义接口。

**接口文件类型**：
- 消息（`.msg`）：用于话题通信的单向数据传递
- 服务（`.srv`）：用于"请求-响应"模式的双向通信（格式：`请求---响应`）
- 动作（`.action`）：用于长时任务的带反馈通信（格式：`目标---结果---反馈`）

### 步骤1：创建接口包
自定义接口需要放在单独的功能包中（推荐命名格式：`xxx_interfaces`）。

1. **创建工作空间与接口包**：
   ```bash
   # 创建工作空间（若已存在可跳过）
   mkdir -p ~/ros2_ws/src
   cd ~/ros2_ws/src

   # 创建接口包（类型为ament_cmake，依赖rosidl_default_generators）
   ros2 pkg create custom_interfaces --build-type ament_cmake --dependencies rosidl_default_generators
   ```

2. **创建接口文件目录**：
   ```bash
   cd custom_interfaces
   mkdir msg srv action  # 分别存放消息、服务、动作文件
   ```

## 自定义接口：消息（Message）
场景：定义一个"学生信息"消息，包含姓名、年龄、成绩三个字段。

### 步骤1：定义消息文件
1. 在`custom_interfaces/msg`目录下创建`Student.msg`文件：
   ```bash
   cd msg
   touch Student.msg
   ```

2. 编辑`Student.msg`（字段格式：`类型 名称`）：
   ```msg
   string name      # 学生姓名
   uint8 age        # 年龄（无符号8位整数）
   float32 score    # 成绩（单精度浮点数）
   ```

### 步骤2：配置编译依赖
1. **修改`package.xml`**（添加接口生成依赖）：
   在`<buildtool_depend>ament_cmake</buildtool_depend>`后添加：
   ```xml
   <build_depend>rosidl_default_generators</build_depend>
   <exec_depend>rosidl_default_runtime</exec_depend>
   <member_of_group>rosidl_interface_packages</member_of_group>
   ```

2. **修改`CMakeLists.txt`**（指定接口文件并生成代码）：
   在`find_package(ament_cmake REQUIRED)`后添加：
   ```cmake
   # 查找接口生成依赖
   find_package(rosidl_default_generators REQUIRED)

   # 指定接口文件（.msg/.srv/.action）
   set(msg_files
     "msg/Student.msg"
   )

   # 生成接口代码
   rosidl_generate_interfaces(${PROJECT_NAME}
     ${msg_files}
     DEPENDENCIES builtin_interfaces  # 依赖系统内置接口
   )

   # 确保其他包能调用该接口
   ament_export_dependencies(rosidl_default_runtime)
   ```

### 步骤3：编译接口包
```bash
cd ~/ros2_ws
colcon build --packages-select custom_interfaces  # 只编译接口包
source install/setup.bash  # 刷新环境
```

**验证接口**：
```bash
ros2 interface show custom_interfaces/msg/Student
```
预期输出：
```
string name
uint8 age
float32 score
```

### 步骤4：Python实现消息发布与订阅
创建一个新的功能包（`python_interface_demo`），实现基于`Student`消息的话题通信。

#### 4.1 创建功能包
```bash
cd ~/ros2_ws/src
ros2 pkg create python_interface_demo --build-type ament_python --dependencies rclpy custom_interfaces
```

#### 4.2 编写消息发布者（publisher）
在`python_interface_demo/python_interface_demo`目录下创建`student_publisher.py`：
```python
#!/usr/bin/env python3

import rclpy
from rclpy.node import Node
from custom_interfaces.msg import Student


class StudentPublisher(Node):
    def __init__(self):
        super().__init__('student_publisher')
        
        # 创建发布者：话题名称"student_info"，队列长度10
        self.publisher_ = self.create_publisher(Student, 'student_info', 10)
        
        # 创建定时器：每2秒发布一次消息
        self.timer_ = self.create_timer(2.0, self.publish_student)
        
        self.get_logger().info('学生信息发布者已启动！')

    def publish_student(self):
        # 创建消息对象
        msg = Student()
        msg.name = '张三'
        msg.age = 18
        msg.score = 95.5
        
        # 发布消息
        self.publisher_.publish(msg)
        self.get_logger().info(f'发布学生信息：姓名={msg.name}, 年龄={msg.age}, 成绩={msg.score}')


def main(args=None):
    rclpy.init(args=args)  # 初始化ROS2
    
    # 创建发布者节点
    publisher = StudentPublisher()
    
    try:
        rclpy.spin(publisher)  # 运行节点
    except KeyboardInterrupt:
        pass
    finally:
        publisher.destroy_node()  # 销毁节点
        rclpy.shutdown()  # 关闭ROS2


if __name__ == '__main__':
    main()
```

#### 4.3 编写消息订阅者（subscriber）
在`python_interface_demo/python_interface_demo`目录下创建`student_subscriber.py`：
```python
#!/usr/bin/env python3

import rclpy
from rclpy.node import Node
from custom_interfaces.msg import Student


class StudentSubscriber(Node):
    def __init__(self):
        super().__init__('student_subscriber')
        
        # 创建订阅者：话题名称"student_info"，队列长度10，回调函数
        self.subscription_ = self.create_subscription(
            Student,
            'student_info',
            self.student_callback,
            10
        )
        
        self.get_logger().info('学生信息订阅者已启动！')

    def student_callback(self, msg):
        # 接收消息的回调函数
        self.get_logger().info(f'收到学生信息：姓名={msg.name}, 年龄={msg.age}, 成绩={msg.score}')


def main(args=None):
    rclpy.init(args=args)
    
    # 创建订阅者节点
    subscriber = StudentSubscriber()
    
    try:
        rclpy.spin(subscriber)
    except KeyboardInterrupt:
        pass
    finally:
        subscriber.destroy_node()
        rclpy.shutdown()


if __name__ == '__main__':
    main()
```

#### 4.4 配置Python包
1. **修改`python_interface_demo/setup.py`**：
   在`entry_points`部分添加可执行文件：
   ```python
   entry_points={
       'console_scripts': [
           'student_pub = python_interface_demo.student_publisher:main',
           'student_sub = python_interface_demo.student_subscriber:main',
       ],
   },
   ```

2. **确认`python_interface_demo/package.xml`**：
   确保已包含依赖：
   ```xml
   <depend>rclpy</depend>
   <depend>custom_interfaces</depend>
   ```

#### 4.5 编译与运行
```bash
# 编译功能包
cd ~/ros2_ws
colcon build --packages-select python_interface_demo
source install/setup.bash

# 启动发布者（新终端）
ros2 run python_interface_demo student_pub

# 启动订阅者（新终端）
ros2 run python_interface_demo student_sub
```

**预期结果**：
- 发布者终端每2秒输出：`发布学生信息：姓名=张三, 年龄=18, 成绩=95.5`
- 订阅者终端同步输出：`收到学生信息：姓名=张三, 年龄=18, 成绩=95.5`

## 自定义接口：服务（Service）
场景：定义一个"加法服务"，请求包含两个整数，响应返回它们的和。

### 步骤1：定义服务文件
1. 在`custom_interfaces/srv`目录下创建`AddTwoInts.srv`文件：
   ```bash
   cd ~/ros2_ws/src/custom_interfaces/srv
   touch AddTwoInts.srv
   ```

2. 编辑`AddTwoInts.srv`（请求和响应用`---`分隔）：
   ```srv
   int64 a  # 请求：第一个整数
   int64 b  # 请求：第二个整数
   ---
   int64 sum  # 响应：两数之和
   ```

### 步骤2：更新接口包编译配置
1. **修改`custom_interfaces/CMakeLists.txt`**：
   在`set(msg_files ...)`后添加服务文件：
   ```cmake
   set(srv_files
     "srv/AddTwoInts.srv"
   )

   # 生成接口时包含srv_files
   rosidl_generate_interfaces(${PROJECT_NAME}
     ${msg_files}
     ${srv_files}
     DEPENDENCIES builtin_interfaces
   )
   ```

### 步骤3：编译接口包
```bash
cd ~/ros2_ws
colcon build --packages-select custom_interfaces
source install/setup.bash
```

**验证服务接口**：
```bash
ros2 interface show custom_interfaces/srv/AddTwoInts
```
预期输出：
```
int64 a
int64 b
---
int64 sum
```

### 步骤4：编写服务端（Server）
在`python_interface_demo/python_interface_demo`目录下创建`add_two_ints_server.py`：
```python
#!/usr/bin/env python3

import rclpy
from rclpy.node import Node
from custom_interfaces.srv import AddTwoInts


class AddTwoIntsServer(Node):
    def __init__(self):
        super().__init__('add_two_ints_server')
        
        # 创建服务端：服务名称"add_two_ints"，回调函数add_callback
        self.srv = self.create_service(AddTwoInts, 'add_two_ints', self.add_callback)
        
        self.get_logger().info('加法服务已启动，等待请求...')

    def add_callback(self, request, response):
        # 服务回调函数：处理请求并返回响应
        response.sum = request.a + request.b
        
        self.get_logger().info(f'收到请求: a={request.a}, b={request.b}')
        self.get_logger().info(f'返回响应: sum={response.sum}')
        
        return response


def main(args=None):
    rclpy.init(args=args)
    
    # 创建服务端节点
    server = AddTwoIntsServer()
    
    try:
        rclpy.spin(server)
    except KeyboardInterrupt:
        pass
    finally:
        server.destroy_node()
        rclpy.shutdown()


if __name__ == '__main__':
    main()
```

### 步骤5：编写客户端（Client）
在`python_interface_demo/python_interface_demo`目录下创建`add_two_ints_client.py`：
```python
#!/usr/bin/env python3

import sys
import rclpy
from rclpy.node import Node
from custom_interfaces.srv import AddTwoInts


class AddTwoIntsClient(Node):
    def __init__(self):
        super().__init__('add_two_ints_client')
        
        # 创建客户端：服务名称"add_two_ints"
        self.client = self.create_client(AddTwoInts, 'add_two_ints')
        
        # 等待服务端上线
        while not self.client.wait_for_service(timeout_sec=1.0):
            self.get_logger().info('服务未就绪，等待中...')

    def send_request(self, a, b):
        # 创建请求消息
        request = AddTwoInts.Request()
        request.a = a
        request.b = b
        
        # 发送请求并等待响应
        future = self.client.call_async(request)
        rclpy.spin_until_future_complete(self, future)
        
        # 处理响应
        if future.result() is not None:
            self.get_logger().info(f'两数之和: {future.result().sum}')
        else:
            self.get_logger().error('服务调用失败')


def main(args=None):
    rclpy.init(args=args)
    
    # 检查输入参数（需要传入两个整数）
    if len(sys.argv) != 3:
        print('用法: ros2 run python_interface_demo add_client 整数1 整数2')
        return
    
    # 创建客户端节点
    client = AddTwoIntsClient()
    
    try:
        # 发送请求
        a = int(sys.argv[1])
        b = int(sys.argv[2])
        client.send_request(a, b)
    except ValueError:
        print('请输入有效的整数')
    finally:
        client.destroy_node()
        rclpy.shutdown()


if __name__ == '__main__':
    main()
```

### 步骤6：配置编译规则并运行
1. **修改`python_interface_demo/setup.py`**：
   在`entry_points`中添加服务端和客户端：
   ```python
   entry_points={
       'console_scripts': [
           'student_pub = python_interface_demo.student_publisher:main',
           'student_sub = python_interface_demo.student_subscriber:main',
           'add_server = python_interface_demo.add_two_ints_server:main',
           'add_client = python_interface_demo.add_two_ints_client:main',
       ],
   },
   ```

2. **编译与运行**：
   ```bash
   cd ~/ros2_ws
   colcon build --packages-select python_interface_demo
   source install/setup.bash

   # 启动服务端（新终端）
   ros2 run python_interface_demo add_server

   # 启动客户端并传入参数（新终端）
   ros2 run python_interface_demo add_client 3 5
   ```

**预期结果**：
- 服务端终端：`收到请求: a=3, b=5` → `返回响应: sum=8`
- 客户端终端：`两数之和: 8`

## 安装常见接口包
ROS2提供了大量预定义接口包，涵盖机器人常用数据类型（如坐标、图像、激光雷达等）。安装后可直接在代码中使用，无需自定义。

### 常用接口包及安装
| 接口包名称         | 用途                          | 安装命令（Humble）                  |
|--------------------|-------------------------------|-------------------------------------|
| geometry_msgs      | 几何数据（点、向量、姿态等）  | sudo apt install ros-humble-geometry-msgs |
| sensor_msgs        | 传感器数据（图像、激光等）    | sudo apt install ros-humble-sensor-msgs   |
| nav_msgs           | 导航数据（路径、里程计等）    | sudo apt install ros-humble-nav-msgs       |
| std_msgs           | 标准数据类型（字符串、布尔等）| sudo apt install ros-humble-std-msgs       |
| tf2_msgs           | 坐标变换数据                  | sudo apt install ros-humble-tf2-msgs       |

**示例**：使用`sensor_msgs/Image`处理图像时，只需在代码中引入：
```python
from sensor_msgs.msg import Image
```

## 动作服务器（Action）
动作（Action）是ROS2中用于长时任务的通信接口，相比服务增加了"反馈"机制（如进度提示），且支持任务取消。

**场景**：定义一个"计数动作"，目标是从1数到N，过程中每秒反馈当前计数，结束后返回总耗时。

### 步骤1：定义动作文件
1. 在`custom_interfaces/action`目录下创建`CountUntil.action`文件：
   ```bash
   cd ~/ros2_ws/src/custom_interfaces/action
   touch CountUntil.action
   ```

2. 编辑`CountUntil.action`（目标、结果、反馈用`---`分隔）：
   ```action
   int64 target  # 目标：计数到target
   int64 period  # 目标：计数间隔（秒）
   ---
   int64 count   # 结果：最终计数
   float32 duration  # 结果：总耗时（秒）
   ---
   int64 current  # 反馈：当前计数
   float32 progress  # 反馈：进度（0.0-1.0）
   ```

### 步骤2：更新接口包编译配置
1. **修改`custom_interfaces/CMakeLists.txt`**：
   添加动作文件并依赖`action_msgs`：
   ```cmake
   set(action_files
     "action/CountUntil.action"
   )

   # 生成接口时包含action_files，依赖action_msgs
   rosidl_generate_interfaces(${PROJECT_NAME}
     ${msg_files}
     ${srv_files}
     ${action_files}
     DEPENDENCIES builtin_interfaces action_msgs
   )
   ```

2. **修改`custom_interfaces/package.xml`**：
   添加动作依赖：
   ```xml
   <depend>action_msgs</depend>
   ```

3. **编译接口包**：
   ```bash
   colcon build --packages-select custom_interfaces
   source install/setup.bash
   ```

### 步骤3：编写动作服务器
在`python_interface_demo/python_interface_demo`目录下创建`count_until_server.py`：
```python
#!/usr/bin/env python3

import rclpy
from rclpy.node import Node
from rclpy.action import ActionServer
from custom_interfaces.action import CountUntil
import time


class CountUntilServer(Node):
    def __init__(self):
        super().__init__('count_until_server')
        
        # 创建动作服务器
        self._action_server = ActionServer(
            self,
            CountUntil,
            'count_until',
            self.execute_callback
        )
        
        self.get_logger().info('计数动作服务器已启动！')

    def execute_callback(self, goal_handle):
        # 执行计数任务（带反馈）
        self.get_logger().info(f'收到计数目标：从1数到{goal_handle.request.target}，间隔{goal_handle.request.period}秒')
        
        # 拒绝无效目标（目标<=0或间隔<=0）
        if goal_handle.request.target <= 0 or goal_handle.request.period <= 0:
            goal_handle.abort()
            return CountUntil.Result()
        
        # 创建反馈和结果对象
        feedback = CountUntil.Feedback()
        result = CountUntil.Result()
        
        start_time = self.get_clock().now()  # 记录开始时间
        count = 0
        
        # 循环计数直到达到目标或任务被取消
        while count < goal_handle.request.target and rclpy.ok():
            # 检查是否需要取消
            if goal_handle.is_cancel_requested:
                goal_handle.canceled()
                self.get_logger().info(f'任务已取消，当前计数：{count}')
                return CountUntil.Result()
            
            # 更新计数和反馈
            count += 1
            feedback.current = count
            feedback.progress = float(count) / goal_handle.request.target  # 计算进度
            
            # 发布反馈
            goal_handle.publish_feedback(feedback)
            self.get_logger().info(f'当前计数：{count}，进度：{feedback.progress:.2f}')
            
            # 等待指定间隔（秒）
            time.sleep(goal_handle.request.period)
        
        # 任务完成，返回结果
        if rclpy.ok():
            result.count = count
            result.duration = (self.get_clock().now() - start_time).nanoseconds / 1e9  # 计算总耗时（秒）
            goal_handle.succeed()
            self.get_logger().info(f'任务完成！总计数：{result.count}，耗时：{result.duration:.2f}秒')
            return result


def main(args=None):
    rclpy.init(args=args)
    
    # 创建动作服务器节点
    server = CountUntilServer()
    
    try:
        rclpy.spin(server)
    except KeyboardInterrupt:
        pass
    finally:
        server.destroy_node()
        rclpy.shutdown()


if __name__ == '__main__':
    main()
```

### 步骤4：编写动作客户端
在`python_interface_demo/python_interface_demo`目录下创建`count_until_client.py`：
```python
#!/usr/bin/env python3

import rclpy
from rclpy.node import Node
from rclpy.action import ActionClient
from custom_interfaces.action import CountUntil


class CountUntilClient(Node):
    def __init__(self):
        super().__init__('count_until_client')
        
        # 创建动作客户端
        self._action_client = ActionClient(self, CountUntil, 'count_until')

    def send_goal(self, target, period):
        # 等待服务器上线
        self.get_logger().info('等待动作服务器...')
        self._action_client.wait_for_server()
        
        # 创建目标消息
        goal_msg = CountUntil.Goal()
        goal_msg.target = target
        goal_msg.period = period
        
        # 发送目标并设置回调
        self._send_goal_future = self._action_client.send_goal_async(
            goal_msg,
            feedback_callback=self.feedback_callback
        )
        
        # 等待目标被接受
        rclpy.spin_until_future_complete(self, self._send_goal_future)
        goal_handle = self._send_goal_future.result()
        
        if not goal_handle.accepted:
            self.get_logger().error('目标被拒绝')
            return
        
        self.get_logger().info('目标被接受，开始执行...')
        
        # 等待结果
        self._get_result_future = goal_handle.get_result_async()
        rclpy.spin_until_future_complete(self, self._get_result_future)
        
        # 处理结果
        result = self._get_result_future.result().result
        self.get_logger().info(f'任务完成！总计数：{result.count}，耗时：{result.duration:.2f}秒')

    def feedback_callback(self, feedback_msg):
        # 反馈回调（接收进度）
        feedback = feedback_msg.feedback
        self.get_logger().info(f'收到反馈：当前计数={feedback.current}，进度={feedback.progress:.2f}')


def main(args=None):
    rclpy.init(args=args)
    
    # 创建动作客户端节点
    client = CountUntilClient()
    
    try:
        # 发送目标：从1数到5，间隔1秒
        client.send_goal(5, 1)
    except KeyboardInterrupt:
        client.get_logger().info('用户中断')
    finally:
        client.destroy_node()
        rclpy.shutdown()


if __name__ == '__main__':
    main()
```

### 步骤5：编译与运行
1. **更新`python_interface_demo/setup.py`**：
   添加动作服务器和客户端：
   ```python
   entry_points={
       'console_scripts': [
           'student_pub = python_interface_demo.student_publisher:main',
           'student_sub = python_interface_demo.student_subscriber:main',
           'add_server = python_interface_demo.add_two_ints_server:main',
           'add_client = python_interface_demo.add_two_ints_client:main',
           'count_server = python_interface_demo.count_until_server:main',
           'count_client = python_interface_demo.count_until_client:main',
       ],
   },
   ```

2. **编译与运行**：
   ```bash
   colcon build --packages-select python_interface_demo
   source install/setup.bash

   # 启动动作服务器（新终端）
   ros2 run python_interface_demo count_server

   # 启动动作客户端（新终端）
   ros2 run python_interface_demo count_client
   ```

**预期结果**：
- 服务器终端：每秒输出当前计数（1→2→3→4→5），最后显示总耗时
- 客户端终端：同步收到反馈，最终显示任务成功结果

## 节点组合
实际机器人系统由多个节点组成（如感知节点、决策节点、执行节点），通过`launch`文件可一键启动所有节点并配置参数。

### 步骤1：创建launch文件
1. 在`python_interface_demo`目录下创建`launch`文件夹：
   ```bash
   cd ~/ros2_ws/src/python_interface_demo
   mkdir launch
   ```

2. 在`launch`目录下创建`interface_demo_launch.py`：
   ```python
   from launch import LaunchDescription
   from launch_ros.actions import Node

   def generate_launch_description():
       return LaunchDescription([
           # 启动学生信息发布者
           Node(
               package='python_interface_demo',
               executable='student_pub',
               name='student_publisher'
           ),
           # 启动学生信息订阅者
           Node(
               package='python_interface_demo',
               executable='student_sub',
               name='student_subscriber'
           ),
           # 启动加法服务端
           Node(
               package='python_interface_demo',
               executable='add_server',
               name='add_two_ints_server'
           ),
           # 启动计数动作服务器
           Node(
               package='python_interface_demo',
               executable='count_server',
               name='count_until_server'
           )
       ])
   ```

### 步骤2：配置launch文件安装路径
修改`python_interface_demo/setup.py`，在`data_files`部分添加：
```python
data_files=[
    ('share/ament_index/resource_index/packages',
        ['resource/' + package_name]),
    ('share/' + package_name, ['package.xml']),
    ('share/' + package_name + '/launch', ['launch/interface_demo_launch.py']),
],
```

### 步骤3：编译与运行
```bash
cd ~/ros2_ws
colcon build --packages-select python_interface_demo
source install/setup.bash

# 启动所有节点
ros2 launch python_interface_demo interface_demo_launch.py
```

**预期结果**：一次性启动4个节点，终端输出各节点的启动信息。

## Python与C++对比
| 特性 | Python | C++ |
|------|--------|-----|
| 开发速度 | 快速，代码简洁 | 较慢，需要编译 |
| 执行效率 | 较慢（解释型） | 快（编译型） |
| 内存管理 | 自动垃圾回收 | 手动管理 |
| 调试便利性 | 简单，支持热重载 | 复杂，需要重新编译 |
| 适用场景 | 原型开发、算法验证 | 性能关键、实时系统 |

## 小结与练习
本章通过Python实战掌握了ROS2接口通信的核心技能：
- 自定义消息、服务、动作接口
- 编写发布者/订阅者、服务端/客户端、动作服务器/客户端
- 用launch文件组合节点

**练习任务**：
1. 自定义一个"图像处理服务"，请求包含图像路径，响应返回图像尺寸（宽×高）。
2. 编写一个动作客户端，发送计数目标后3秒主动取消任务，观察服务器的取消处理逻辑。
3. 扩展launch文件，添加动作客户端节点，并通过`ros2 param set`动态修改学生信息发布频率。
4. 比较Python和C++版本的代码差异，理解两种语言的编程风格。

下一章将讲解ROS2的坐标变换（TF2）和传感器数据处理，为机器人导航与感知打下基础。 