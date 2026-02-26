# 第2章：利用小海龟示例讲解ROS重要概念（上）


## 课前准备
上节课我们明白了ROS是什么，配置好了虚拟机环境，装好了开发使用的ubuntu系统，并装好了ROS系统。在进入本章节之前，你需要具有以下技能：
- 基础Linux命令行使用能力


## 本章的重要工具介绍

### 🌊 小海龟（Turtlesim）：ROS2的"幼儿园"
小海龟是 ROS2 自带的一个虚拟海龟绘图工具，就像是给机器人初学者准备的 "幼儿园"。实际上，小海龟是一个简化版的机器人。想象一下：
- 有一个画布（仿真环境），中间有一只可爱的小海龟🐢
- 你可以给海龟发指令："前进 100 步""左转 90 度"
- 海龟一边走，尾巴会拖着 "颜料"，在画布上画出线条
- 最终，你可以用简单的指令画出正方形、三角形等图形


### 🎨 rqt：ROS2的"瑞士军刀工具箱"
rqt 是 ROS2 的图形化工具集，就像是一个装满各种调试工具的 "瑞士军刀"。它提供了直观的界面，让你不用写代码也能监控和调试 ROS2 系统。比如：
- 用 `Node Graph` 可视化节点之间的通信关系
- 用 `Service Caller` 图形化调用服务
- 用 `Topic Monitor` 实时查看话题中的消息内容


## 安装指南（如果已经安装了完整版ROS则不需要再手动安装）

### 任务1：安装turtlesim
1. 打开新终端，激活 ROS 2 环境（若未自动激活）：  
   `source /opt/ros/humble/setup.bash`  # 或你的工作空间环境  
2. 安装 turtlesim 包（适用于 ROS 2 Humble 版本）：  
   `sudo apt update`  
   `sudo apt install ros-humble-turtlesim`  
3. 验证安装：  
   `ros2 pkg executables turtlesim`  
   预期输出：显示 turtlesim 的可执行文件（如 turtlesim_node、turtle_teleop_key 等）。
4. 运行 turtlesim 主节点：  
   `ros2 run turtlesim turtlesim_node`  


### 任务2：安装使用RQT
1. 打开新终端，安装 rqt 及其相关插件：  
   `sudo apt update`  
   `sudo apt install '~nros-humble-rqt*'`  # 安装所有 rqt 相关包  
2. 启动 rqt：  
   `rqt`  
3. 打开服务调用器：  
   - 在 rqt 窗口顶部菜单选择 Plugins → Services → Service Caller。  
   - 若插件列表为空，关闭 rqt 并重新运行：`rqt --force-discover`。  


## ROS重要概念详解

### 消息（Message）
如果把 ROS2 比作一个热闹的 "机器人小镇"，那消息（Message）就是小镇居民们交流的 "纸条" 或 "语音消息"——它们是机器人各个部件之间传递信息的 "语言载体"。

想象一下：
- 机器人的 "眼睛"（摄像头）看到了一个红色小球
- 它想把这个信息告诉 "大脑"（决策模块）
- 这时候，"眼睛"就会写一张 "纸条"，上面按固定格式写着：
  "看到物体，颜色=红，形状=圆，距离=1米"
- 这张 "纸条"就是一条消息

这些 "纸条"不是随便写的，ROS2早就规定了各种 "纸条模板"（消息类型）：
- "坐标纸条"（geometry_msgs/Point）：固定要写x、y、z三个数字
- "图片纸条"（sensor_msgs/Image）：要写清楚图片的宽度、高度、像素数据
- "情绪纸条"（自定义消息）：可以自己定义格式，比如"状态=开心，电量=80%"

消息的核心作用：让机器人各部件用统一的"语言"传递信息。


### 节点（Node）
节点：机器人系统的"功能模块"

在机器人小镇里：
- "眼睛" = 摄像头节点
- "大脑" = 算法节点
- "手臂" = 电机控制节点

![节点-主题与服务交互](image/Nodes-TopicandService.gif)

节点特性：
1. 每个节点都是独立的可执行程序
2. 负责特定的功能
3. 不需要关心其他节点的内部实现（只关心接口）
4. 可以进行移植在不同的设备上

节点通信：节点的"社交网络"
在 ROS2 中，节点通过ROS图（ROS Graph）连接：
- 话题（Topic）："广播式"通信
- 服务（Service）："请求-响应"式通信

ROS2的三种接口：
1. 话题
2. 服务
3. 行为


### 话题（Topic）
一句话概括：机器人世界的"广播频道"

**单发布者-单订阅者模式：**
![Topic-SinglePublisherandSingleSubscriber](image/Topic-SinglePublisherandSingleSubscriber.gif)

**多发布者-多订阅者模式：**
![Topic-MultiplePublisherandMultipleSubscriber](image/Topic-MultiplePublisherandMultipleSubscriber.gif)

示例：
- "眼睛"（摄像头节点）发现障碍物
- 它打开"障碍物检测"广播频道（话题）
- 对着频道喊："前方3米有障碍物！"
- "刹车系统"和"路线规划器"节点都在监听这个频道

关键角色：
- 发布者（Publisher）：在话题里持续"喊话"
- 订阅者（Subscriber）：收听话题内容


### 服务（Service）
一句话概括：机器人世界里的"客服"

工作模式：
1. 你（客户端）打电话给客服："帮我查账户余额"（请求）
2. 客服（服务端）查询后回复："余额是1000元"（响应）

特性：
- 一对一
- 同步
- 有明确目的


### 参数（Parameter）
一句话概括：ROS2的配置中心，"可调节选项"

类比：
- 台灯的亮度和色温调节
- 摄像头的分辨率设置
- PID控制器的比例系数

特点：
- 可调节的数值或选项
- 可查、可改、可同步


## 实操环节：用小海龟玩转ROS核心概念


### 准备工作：启动小海龟系统
在开始实操前，我们需要先启动小海龟的核心组件。请按顺序打开**3个终端**（快捷键：`Ctrl+Alt+T`，每次打开新终端都需要先激活ROS环境）：

1. **终端1（小海龟仿真节点）**：  
   输入命令启动小海龟主节点：  
   ```bash
   source /opt/ros/humble/setup.bash
   ros2 run turtlesim turtlesim_node
   ```  
   预期结果：弹出一个白色窗口，中间有一只随机样式的小海龟（每次启动样式可能不同）。


2. **终端2（键盘控制节点）**：  
   输入命令启动键盘控制器：  
   ```bash
   source /opt/ros/humble/setup.bash
   ros2 run turtlesim turtle_teleop_key
   ```  
   预期结果：终端显示提示信息 `Use arrow keys to move the turtle. Press G|B|V|C|D|E|R|T to rotate.`，此时按键盘方向键（↑↓←→），终端1的小海龟会移动，尾巴会留下轨迹。


3. **终端3（工具命令终端）**：  
   用于输入各种ROS工具命令，先激活环境：  
   ```bash
   source /opt/ros/humble/setup.bash
   ```  


### 实操1：理解「节点（Node）」—— 识别系统中的功能模块
节点是ROS系统的最小功能单元，我们可以通过工具查看当前运行的节点：

1. 在**终端3**输入命令查看所有节点：  
   ```bash
   ros2 node list
   ```  
   预期输出：  
   ```
   /teleop_turtle
   /turtlesim
   ```  
   说明：  
   - `/turtlesim`：终端1启动的小海龟仿真节点（负责显示和执行运动）  
   - `/teleop_turtle`：终端2启动的键盘控制节点（负责接收键盘输入并发送运动指令）  


2. 查看节点详情（以`turtlesim`节点为例）：  
   在**终端3**输入：  
   ```bash
   ros2 node info /turtlesim
   ```  
   预期输出包含三类信息：  
   - 订阅的话题（Subscribers）：节点接收的信息来源（如`/turtle1/cmd_vel`）  
   - 发布的话题（Publishers）：节点发送的信息（如`/turtle1/pose`）  
   - 提供的服务（Services）：节点能响应的请求（如`/turtle1/set_pen`）  


### 实操2：理解「话题（Topic）」与「消息（Message）」—— 追踪节点间的"悄悄话"
话题是节点间传递消息的"通道"，消息是传递的具体内容。我们通过小海龟的运动指令和位置信息来理解：


#### 步骤1：查看所有话题
在**终端3**输入：  
```bash
ros2 topic list
```  
预期输出（部分关键话题）：  
```
/turtle1/cmd_vel    # 运动指令话题（键盘控制节点→小海龟节点）
/turtle1/pose       # 位置信息话题（小海龟节点→外界）
/parameter_events   # 参数变化话题
/rosout             # 日志话题
```  


#### 步骤2：查看话题中的消息内容
以`/turtle1/pose`（小海龟位置信息）为例，在**终端3**输入：  
```bash
ros2 topic echo /turtle1/pose
```  
此时按终端2的方向键移动小海龟，终端3会实时输出消息：  
```
x: 5.544444561004639
y: 5.544444561004639
theta: 0.0
linear_velocity: 0.0
angular_velocity: 0.0
---
```  
说明：这是`turtlesim/msg/Pose`类型的消息，包含5个字段（对应"消息"概念中的"纸条模板"）。


#### 步骤3：手动发布消息控制小海龟（替代键盘控制）
我们可以绕过键盘控制节点，直接向`/turtle1/cmd_vel`话题发布消息让海龟移动。  

**连续发布消息（让海龟持续移动）：**
在**终端3**输入以下命令：
```bash
ros2 topic pub /turtle1/cmd_vel geometry_msgs/msg/Twist "{linear: {x: 2.0, y: 0.0, z: 0.0}, angular: {x: 0.0, y: 0.0, z: 1.8}}"
```

![连续发布消息](image/pub_stream.png)

**单次发布消息（让海龟移动一次）：**
```bash
ros2 topic pub --once /turtle1/cmd_vel geometry_msgs/msg/Twist "{linear: {x: 1.0, y: 0.0, z: 0.0}, angular: {x: 0.0, y: 0.0, z: 0.0}}"
```

![单次发布消息](image/pub_once.png)

参数说明：  
- `--once`：只发布一次消息  
- `geometry_msgs/msg/Twist`：消息类型（运动速度模板）  
- `linear.x: 1.0`：x方向线速度为1m/s（向前）  

预期结果：小海龟向前移动一段距离后停下。

进阶尝试：发布旋转指令（让海龟原地转半圈）：  
```bash
ros2 topic pub --rate 1 /turtle1/cmd_vel geometry_msgs/msg/Twist "{linear: {x: 0.0}, angular: {z: 1.57}}"
```  
`--rate 1`表示每秒发布1次，`angular.z: 1.57`（≈π/2弧度），运行4秒后按`Ctrl+C`停止，海龟刚好转半圈。


### 实操3：理解「服务（Service）」—— 给小海龟"发指令"
服务是"请求-响应"模式的通信，比如让小海龟生成新伙伴、改变画笔颜色等。

**单客户端-单服务端模式：**
![服务单客户端交互](image/Service-SingleServiceClient.gif)

**多客户端-单服务端模式：**
![服务多客户端交互](image/Service-MultipleServiceClient.gif)

### 实操4：理解「动作（Action）」—— 长时间任务处理
动作是ROS2中处理长时间任务的通信机制，比如导航、路径规划等。

![动作示意图](image/Action-SingleActionClient.gif)


#### 步骤1：查看所有服务
在**终端3**输入：  
```bash
ros2 service list
```  
关键服务举例：  
- `/spawn`：生成新海龟（请求：新海龟的位置、名称；响应：是否成功）  
- `/kill`：删除指定海龟（请求：海龟名称；响应：是否成功）  
- `/turtle1/set_pen`：修改画笔参数（颜色、线宽等）  


#### 步骤2：调用`/spawn`服务生成新海龟
方法1：命令行调用  
在**终端3**输入：  
```bash
ros2 service call /spawn turtlesim/srv/Spawn "{x: 2.0, y: 2.0, theta: 0.0, name: 'turtle2'}"
```  
参数说明：  
- `x:2.0, y:2.0`：新海龟的初始位置  
- `theta:0.0`：初始朝向（向右）  
- `name: 'turtle2'`：新海龟的名称  

预期结果：小海龟窗口中出现第二只海龟（turtle2），终端3输出响应`success: True`。

![生成新海龟](image/spawn.png)


方法2：用rqt图形化调用（更直观）  
1. 在**新终端**启动rqt：  
   ```bash
   source /opt/ros/humble/setup.bash
   rqt
   ```  
2. 打开服务调用器：`Plugins → Services → Service Caller`  
3. 在"Service"下拉框选择`/spawn`  
4. 填写请求参数（例如x=8.0, y=5.0, name=turtle3），点击"Call"  
5. 预期结果：生成第三只海龟turtle3  


#### 步骤3：调用`/turtle1/set_pen`修改画笔颜色
在**终端3**输入（将turtle1的画笔改为红色，线宽3）：  
```bash
ros2 service call /turtle1/set_pen turtlesim/srv/SetPen "{r: 255, g: 0, b: 0, width: 3, off: 0}"
```  
参数说明：  
- `r/g/b`：RGB颜色值（0-255）  
- `width`：线宽（像素）  
- `off:0`：画笔开启（1为关闭）  

移动turtle1后，轨迹会变成红色粗线。


### 实操5：理解「参数（Parameter）」—— 调整小海龟的"设置"
参数是节点的配置项，比如小海龟窗口的背景色、海龟运动速度限制等。


#### 步骤1：查看`turtlesim`节点的所有参数
在**终端3**输入：  
```bash
ros2 param list /turtlesim
```  
预期输出：  
```
background_b  # 背景色蓝色分量
background_g  # 背景色绿色分量
background_r  # 背景色红色分量
```  


#### 步骤2：查看参数当前值
```bash
ros2 param get /turtlesim background_r
```  
预期输出：`Integer value is: 0`（默认背景红色分量为0）  


#### 步骤3：修改参数（改变背景色）
输入命令将背景改为天蓝色（r=0, g=191, b=255）：  
```bash
ros2 param set /turtlesim background_g 191
ros2 param set /turtlesim background_b 255
```  
预期结果：小海龟窗口背景立即变为天蓝色（无需重启节点）。

![参数设置效果](image/set.png)

如果想保存修改（下次启动生效），可以将参数保存到文件：  
```bash
ros2 param dump /turtlesim > turtlesim_params.yaml
```  
下次启动时加载：  
```bash
ros2 run turtlesim turtlesim_node --ros-args --params-file turtlesim_params.yaml
```  


### 实操6：用rqt_graph可视化ROS图
ROS图（ROS Graph）是节点、话题、服务的关系图，用rqt可以直观展示：

![rqt_graph](image/rqt_graph.png)  

1. 在rqt窗口中打开`Plugins → Introspection → Node Graph`  
2. 预期显示：  
   - 两个节点：`/turtlesim`和`/teleop_turtle`  
   - 一条话题连接：`/teleop_turtle`通过`/turtle1/cmd_vel`向`/turtlesim`发送消息  
   - （如果生成了turtle2）还会看到`/turtlesim`与`/turtle2`相关的话题  

通过图形可以清晰看到：键盘控制节点是`/turtle1/cmd_vel`的发布者，小海龟节点是该话题的订阅者（对应"节点通信"的概念）。

**添加echo节点后的图形变化：**
当我们运行`ros2 topic echo`命令时，会创建新的订阅节点，图形会发生变化：

![rqt_graph2](image/rqt_graph2.png)

**查看pose话题的图形：**
当我们在pose话题上运行echo时，可以看到turtlesim节点也在发布位置信息：

![rqt_graph3](image/rqt_graph3.png)


### 小结与练习
通过小海龟实操，我们用直观的方式理解了ROS的核心概念：  
- 节点是功能模块（如`turtlesim`负责仿真，`teleop_turtle`负责键盘控制）  
- 话题是消息的"通道"（如`/cmd_vel`传递运动指令）  
- 服务是"请求-响应"工具（如`/spawn`生成新海龟）  
- 参数是可调节的配置（如背景色）  


**练习任务**：  
1. 用`ros2 topic pub`命令让小海龟画一个正方形（提示：每次前进后转90度）。  
2. 生成3只海龟，分别用不同颜色的画笔在窗口中画图案。  
3. 用rqt的Service Caller调用`/kill`服务删除turtle2，观察Node Graph的变化。  


下一章我们将深入讲解ROS的通信机制和自定义接口，为编写自己的ROS节点做准备！