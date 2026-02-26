# 第3章：第一个ROS2示例（Python版）

## 一、前置说明
本教程将使用 Python 开发 ROS 2 节点，需提前确保已安装 ROS 2（如 Humble、Iron 等版本），并配置好基础开发环境。若未安装，可参考 ROS 2 官方安装文档。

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
# --build-type ament_cmake：指定编译类型为 Python（ament_cmake 是 ROS 2 中 Python 包的标准编译系统）
# --dependencies rclpy：声明依赖 rclpy（ROS 2 Python 核心库，提供节点、通信等基础功能）
ros2 pkg create --build-type ament_cmake trd_driver --dependencies rclpy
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
            ├── CMakeLists.txt  # Python 编译规则（核心文件）
            ├── package.xml     # 包信息（名称、版本、依赖等）
            └── src/            # 源文件存放目录（Python 规范）
```

## 3. 创建 HelloWorld 节点（Python）
节点（Node） 是 ROS 2 中执行具体功能的进程，如传感器数据采集、控制指令发布等。一个功能包可包含多个节点。

### 3.1 创建节点文件
在 `~/ros2_ws/src/trd_driver/src/` 目录下创建 `hello_world_node.py`：

```python
#!/usr/bin/env python3
import rclpy
from rclpy.node import Node

def main(args=None):
    # 初始化 ROS 2
    rclpy.init(args=args)
    
    # 创建节点（节点名必须唯一）
    node = Node('hello_world_node')
    
    # 打印日志
    node.get_logger().info('Hello World!')
    
    # 保持节点运行
    rclpy.spin(node)
    
    # 关闭 ROS 2
    node.destroy_node()
    rclpy.shutdown()

if __name__ == '__main__':
    main()
```

### 3.2 配置编译规则（CMakeLists.txt）
编辑功能包根目录下的 `CMakeLists.txt`（路径：`~/ros2_ws/src/trd_driver/CMakeLists.txt`），替换为以下内容：

```cmake
cmake_minimum_required(VERSION 3.5)
project(trd_driver)

# 查找依赖包
find_package(ament_cmake REQUIRED)
find_package(rclpy REQUIRED)

# 安装 Python 可执行文件
install(
  PROGRAMS
    src/hello_world_node.py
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
若编译无报错，工作区根目录会生成 build（编译中间文件）、install（安装产物）、log（日志）三个文件夹。可检查 `install/trd_driver/lib/trd_driver/` 目录，确认是否生成 `hello_world_node.py` 可执行文件。

### 3.4 运行节点
```shell
# 加载工作区环境
source install/setup.bash
# 运行节点
ros2 run trd_driver hello_world_node.py
```

预期输出：终端会显示 `[INFO] [hello_world_node]: Hello World!`，表示节点运行成功。

## 4. 扩展：发布者与订阅者（Python）
ROS 2 最核心的功能是节点间通信，发布者（Publisher） 与 订阅者（Subscriber） 是最基础的通信模式（通过「话题（Topic）」传递消息）。

### 4.1 发布者节点（talker_node）
发布者节点会定时向「chatter」话题发布字符串消息。

#### 步骤 1：创建发布者代码
在 `~/ros2_ws/src/trd_driver/src/` 目录下创建 `talker_node.py`：

```python
#!/usr/bin/env python3
import rclpy
from rclpy.node import Node
from std_msgs.msg import String

class Talker(Node):
    def __init__(self):
        super().__init__('talker')
        # 创建发布者（消息类型为String，话题名为chatter，队列长度10）
        self.publisher_ = self.create_publisher(String, 'chatter', 10)
        # 创建定时器（500ms触发一次）
        timer_period = 0.5  # seconds
        self.timer = self.create_timer(timer_period, self.timer_callback)
        self.count_ = 0

    def timer_callback(self):
        msg = String()
        msg.data = f'Hello, world! {self.count_}'
        self.publisher_.publish(msg)
        self.get_logger().info(f'发布: "{msg.data}"')
        self.count_ += 1

def main(args=None):
    rclpy.init(args=args)
    node = Talker()
    rclpy.spin(node)
    node.destroy_node()
    rclpy.shutdown()

if __name__ == '__main__':
    main()
```

### 4.2 订阅者节点（listener_node）
订阅者节点会监听「chatter」话题，接收并打印发布者发送的消息。

#### 步骤 1：创建订阅者代码
在 `~/ros2_ws/src/trd_driver/src/` 目录下创建 `listener_node.py`：

```python
#!/usr/bin/env python3
import rclpy
from rclpy.node import Node
from std_msgs.msg import String

class Listener(Node):
    def __init__(self):
        super().__init__('listener')
        # 创建订阅者（消息类型为String，话题名为chatter，回调函数）
        self.subscription = self.create_subscription(
            String,
            'chatter',
            self.topic_callback,
            10)
        self.subscription  # prevent unused variable warning

    def topic_callback(self, msg):
        self.get_logger().info(f'收到: "{msg.data}"')

def main(args=None):
    rclpy.init(args=args)
    node = Listener()
    rclpy.spin(node)
    node.destroy_node()
    rclpy.shutdown()

if __name__ == '__main__':
    main()
```

### 4.3 更新编译规则（CMakeLists.txt）
修改 `CMakeLists.txt` 添加新节点的编译规则：

```cmake
cmake_minimum_required(VERSION 3.5)
project(trd_driver)

# 查找依赖包
find_package(ament_cmake REQUIRED)
find_package(rclpy REQUIRED)
find_package(std_msgs REQUIRED)

# 安装 Python 可执行文件
install(
  PROGRAMS
    src/hello_world_node.py
    src/talker_node.py
    src/listener_node.py
  DESTINATION lib/${PROJECT_NAME}
)

ament_package()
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
ros2 run trd_driver talker_node.py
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
ros2 run trd_driver listener_node.py
```
预期输出：实时接收发布者消息并打印，如：
```
[INFO] [listener]: 收到: 'Hello, world! 0'
[INFO] [listener]: 收到: 'Hello, world! 1'
```

## 5. 常见问题与注意事项
1. **编译报错**：  
   - 若提示「找不到 rclpy」：检查是否安装 ROS 2 开发库（`sudo apt install ros-<版本>-rclpy`）。  
   - 若提示「文件不存在」：检查代码路径是否与 CMakeLists.txt 中 install 声明的路径一致。

2. **运行时报「未找到节点」**：  
   - 确保已执行 `source install/setup.bash`（每次新终端都需执行）。  
   - 检查 `ros2 run` 命令的包名和可执行文件名是否与 CMakeLists.txt 中一致。

3. **节点名称冲突**：  
   - 同一 ROS 网络中，节点名称必须唯一（如两个终端同时运行 hello_world_node 会报错）。

4. **Python 文件权限**：  
   - 确保 Python 文件有执行权限：`chmod +x src/*.py`

## 总结
本教程通过 Python 实现了 ROS 2 基础开发流程：从工作区创建、功能包配置，到 HelloWorld 节点及发布者-订阅者通信。核心知识点包括：  
- 工作区与功能包的组织逻辑  
- CMakeLists.txt 编译规则配置（Python 版本）  
- 节点初始化、日志输出、话题通信的基本用法

掌握这些内容后，可进一步学习 ROS 2 的服务（Service）、动作（Action）等高级通信模式。
