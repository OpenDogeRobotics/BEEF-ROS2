# 第7章：URDF与机器人模型

**目标：** 学习如何使用URDF（统一机器人描述格式）构建机器人模型  
**教程等级：** 中级  
**时间：** 60分钟  

## 目录

- [7.1 URDF简介](#71-urdf简介)
- [7.2 从零开始构建URDF视觉机器人模型](#72-从零开始构建urdf视觉机器人模型)
- [7.3 构建可移动机器人模型](#73-构建可移动机器人模型)
- [7.4 为URDF模型添加物理和碰撞属性](#74-为urdf模型添加物理和碰撞属性)
- [7.5 使用Xacro简化URDF文件](#75-使用xacro简化urdf文件)
- [7.6 在C++中使用URDF与机器人状态发布器](#76-在c中使用urdf与机器人状态发布器)
- [7.7 在Python中使用URDF与机器人状态发布器](#77-在python中使用urdf与机器人状态发布器)
- [7.8 导出URDF文件](#78-导出urdf文件)
- [7.9 实战案例：FishBot机器人模型](#79-实战案例fishbot机器人模型)

## 7.1 URDF简介

URDF（统一机器人描述格式）是用于在ROS中指定机器人几何结构和组织关系的文件格式。它使用XML格式来描述机器人的各个组件，包括：

- **链接（Link）**：机器人的物理部件
- **关节（Joint）**：连接各个链接的关节
- **视觉（Visual）**：用于可视化的几何形状
- **碰撞（Collision）**：用于碰撞检测的几何形状
- **惯性（Inertial）**：物理属性

URDF文件是ROS机器人开发的基础，它定义了机器人的结构，使得我们可以在RViz中可视化机器人，在Gazebo中进行仿真，以及进行路径规划等任务。

## 7.2 从零开始构建URDF视觉机器人模型

### 7.2.1 单一形状

首先，我们将探索一个简单形状。这是您能创建的最简单的URDF。

```xml
<?xml version="1.0"?>
<robot name="myfirst">
  <link name="base_link">
    <visual>
      <geometry>
        <cylinder length="0.6" radius="0.2"/>
      </geometry>
    </visual>
  </link>
</robot>
```

用通俗语言解释：这是一个名为`myfirst`的机器人，仅包含一个链接（即部件），其视觉组件是一个长0.6米、半径0.2米的圆柱体。

要检查模型，请启动`display.launch.py`文件：

```bash
ros2 launch urdf_tutorial display.launch.py model:=urdf/01-myfirst.urdf
```

启动后，您应该会在RViz中看到一个简单的圆柱体。由于图片文件不可用，这里用文字描述：一个蓝色的圆柱体，长度为0.6米，半径为0.2米，位于RViz的3D视图中。

> **注意：** 原始图片显示了一个简单的圆柱体模型在RViz中的可视化效果。

注意事项：
- 固定坐标系是网格中心所在的变换框架。这里是由我们的单一链接base_link定义的框架。
- 默认情况下，视觉元素（圆柱体）的原点位于其几何中心。因此，圆柱体的一半位于网格下方。

### 7.2.2 多重形状

现在让我们看看如何添加多个形状/链接。如果我们只是向urdf添加更多链接元素，解析器将不知道将它们放在哪里。因此，我们必须添加关节。关节元素可以指代灵活和不灵活的关节。我们将从刚性或固定关节开始。

```xml
<?xml version="1.0"?>
<robot name="multipleshapes">
  <link name="base_link">
    <visual>
      <geometry>
        <cylinder length="0.6" radius="0.2"/>
      </geometry>
    </visual>
  </link>
  
  <link name="right_leg">
    <visual>
      <geometry>
        <box size="0.6 0.1 0.2"/>
      </geometry>
    </visual>
  </link>
  
  <joint name="base_to_right_leg" type="fixed">
    <parent link="base_link"/>
    <child link="right_leg"/>
  </joint>
</robot>
```

* 注意我们如何定义一个0.6m x 0.1m x 0.2m的盒子
* 关节是根据父级和子级定义的。URDF最终是一个具有一个根链接的树结构。这意味着腿的位置取决于base_link的位置。

> **注意：** 原始图片显示了多个形状（圆柱体和盒子）在RViz中的可视化效果，两个形状相互重叠。

两个形状相互重叠，因为它们共享相同的原点。如果我们希望它们不重叠，必须定义更多原点。

### 7.2.3 原点设置

R2D2的腿连接到躯干上半部分的侧面。所以这就是我们指定关节原点的位置。此外，它不是连接到腿的中间，而是连接到上部，因此我们也必须偏移腿的原点。我们还旋转腿使其直立。

```xml
<joint name="base_to_right_leg" type="fixed">
  <parent link="base_link"/>
  <child link="right_leg"/>
  <origin xyz="-0.22 0 0.25" rpy="0 0 0"/>
</joint>

<link name="right_leg">
  <visual>
    <origin xyz="0 0 -0.3" rpy="0 1.57075 0"/>
    <geometry>
      <box size="0.6 0.1 0.2"/>
    </geometry>
  </visual>
</link>
```

* 让我们先检查关节的原点。它是根据父级的参考框架定义的。因此，我们在y方向（向左，但相对于轴向右）为-0.22米，在z方向（向上）为0.25米。
* 现在，看看腿的视觉原点，它既有xyz偏移也有rpy偏移。这定义了视觉元素的中心应相对于其原点的位置。

> **注意：** 原始图片显示了正确设置原点后的机器人模型，腿部件正确地连接到躯干侧面，不再重叠。

### 7.2.4 材质应用

让我们看看材质标签，为机器人添加颜色。

```xml
<material name="blue">
  <color rgba="0 0 0.8 1"/>
</material>

<link name="base_link">
  <visual>
    <geometry>
      <cylinder length="0.6" radius="0.2"/>
    </geometry>
    <material name="blue"/>
  </visual>
</link>
```

* 主体现在是蓝色的。我们定义了一个名为"blue"的新材质，红、绿、蓝和alpha通道分别定义为0,0,0.8和1。
* 您也可以从视觉元素内部定义材质标签，甚至在其他链接中引用它。

> **注意：** 原始图片显示了应用材质后的机器人模型，不同部件具有不同的颜色（蓝色躯干，白色腿部等）。

### 7.2.5 完成模型

现在我们用几个更多的形状完成模型：脚、轮子和头部。最值得注意的是，我们添加了一个球体和一些网格。

```xml
<link name="head">
  <visual>
    <geometry>
      <sphere radius="0.2"/>
    </geometry>
    <material name="white"/>
  </visual>
</link>

<link name="left_gripper">
  <visual>
    <origin xyz="0 0 0" rpy="0 0 0"/>
    <geometry>
      <mesh filename="package://urdf_tutorial/meshes/l_finger.dae"/>
    </geometry>
  </visual>
</link>
```

添加球体的方法应该相当直观。网格是从PR2借用的。它们是您必须指定路径的单独文件。您应该使用`package://包名/路径`表示法。

* 网格可以以多种不同格式导入。STL相当常见，但引擎也支持DAE，它可以有自己的颜色数据。
* 也可以使用相对缩放参数或边界框大小来调整网格大小。

> **注意：** 原始图片显示了完整的R2D2风格机器人模型，包含头部（球体）、躯干（圆柱体）、腿部（盒子）和网格部件。

就这样。一个类似R2D2的URDF模型。现在您可以继续下一步，使其移动。

## 7.3 构建可移动机器人模型

在上一节中，我们创建了一个静态的机器人模型。现在，我们将添加可移动的关节，使机器人能够运动。

### 7.3.1 添加可移动关节

要将静态模型转换为可移动模型，我们需要将固定关节替换为其他类型的关节：

- **revolute**：旋转关节（如轮子）
- **prismatic**：移动关节（如线性执行器）
- **continuous**：连续旋转关节
- **planar**：平面关节

```xml
<joint name="head_swivel" type="continuous">
  <parent link="base_link"/>
  <child link="head"/>
  <axis xyz="0 0 1"/>
  <origin xyz="0 0 0.3"/>
</joint>
```

### 7.3.2 关节限制

对于大多数关节，您需要指定运动限制：

```xml
<joint name="head_swivel" type="continuous">
  <parent link="base_link"/>
  <child link="head"/>
  <axis xyz="0 0 1"/>
  <origin xyz="0 0 0.3"/>
  <limit lower="-1.0" upper="1.0" effort="100" velocity="1.0"/>
</joint>
```

- **lower/upper**：关节角度限制（弧度）
- **effort**：最大扭矩
- **velocity**：最大角速度

### 7.3.3 使用joint_state_publisher

要可视化可移动的机器人，您需要使用`joint_state_publisher`：

```bash
ros2 launch urdf_tutorial display.launch.py model:=urdf/06-flexible.urdf
```

这将启动RViz和一个GUI，允许您移动关节。

#### 实际演示效果

当您运行上述命令后，您将看到一个类似R2D2的机器人模型，可以通过GUI控制其关节运动：

![R2D2演示动画](images/r2d2_rviz_demo.gif)

这个GIF展示了机器人在RViz中的实际运行效果，包括：
- 机器人的完整3D模型
- 关节状态发布器的GUI控制界面
- 实时关节运动效果
- 机器人状态的可视化

## 7.4 为URDF模型添加物理和碰撞属性

### 7.4.1 碰撞几何

碰撞几何用于碰撞检测，通常与视觉几何相同，但可以简化以提高性能：

```xml
<link name="base_link">
  <visual>
    <geometry>
      <cylinder length="0.6" radius="0.2"/>
    </geometry>
  </visual>
  <collision>
    <geometry>
      <cylinder length="0.6" radius="0.2"/>
    </geometry>
  </collision>
</link>
```

### 7.4.2 惯性属性

惯性属性对于物理仿真很重要：

```xml
<link name="base_link">
  <visual>
    <geometry>
      <cylinder length="0.6" radius="0.2"/>
    </geometry>
  </visual>
  <collision>
    <geometry>
      <cylinder length="0.6" radius="0.2"/>
    </geometry>
  </collision>
  <inertial>
    <mass value="10"/>
    <inertia ixx="0.4" ixy="0" ixz="0" iyy="0.4" iyz="0" izz="0.2"/>
  </inertial>
</link>
```

- **mass**：链接的质量（千克）
- **inertia**：惯性张量（3x3矩阵）

## 7.5 使用Xacro简化URDF文件

### 7.5.1 Xacro简介

Xacro（XML Macros）是一种XML宏语言，可以帮助您创建更简洁、更易维护的URDF文件。

### 7.5.2 宏定义

```xml
<?xml version="1.0"?>
<robot xmlns:xacro="http://www.ros.org/wiki/xacro" name="firefighter">
  
  <!-- 定义宏 -->
  <xacro:macro name="default_inertial" params="mass">
    <inertial>
      <mass value="${mass}" />
      <inertia ixx="1.0" ixy="0.0" ixz="0.0" iyy="1.0" iyz="0.0" izz="1.0" />
    </inertial>
  </xacro:macro>
  
  <!-- 使用宏 -->
  <link name="base_link">
    <visual>
      <geometry>
        <cylinder length="0.6" radius="0.2"/>
      </geometry>
    </visual>
    <xacro:default_inertial mass="10"/>
  </link>
</robot>
```

### 7.5.3 参数化

```xml
<xacro:property name="width" value="0.2" />
<xacro:property name="bodylen" value="0.6" />

<link name="base_link">
  <visual>
    <geometry>
      <cylinder length="${bodylen}" radius="${width}"/>
    </geometry>
  </visual>
</link>
```

### 7.5.4 包含文件

```xml
<?xml version="1.0"?>
<robot xmlns:xacro="http://www.ros.org/wiki/xacro" name="firefighter">
  <xacro:include filename="$(find urdf_tutorial)/urdf/materials.xacro" />
  <xacro:include filename="$(find urdf_tutorial)/urdf/body.xacro" />
</robot>
```

## 7.6 在C++中使用URDF与机器人状态发布器

### 7.6.1 机器人状态发布器

机器人状态发布器读取URDF文件，并发布机器人的当前状态。

```cpp
#include <urdf/model.h>
#include <robot_state_publisher/robot_state_publisher.h>

int main(int argc, char** argv)
{
  // 初始化ROS节点
  ros::init(argc, argv, "robot_state_publisher");
  
  // 创建机器人状态发布器
  robot_state_publisher::RobotStatePublisher rsp;
  
  // 加载URDF
  urdf::Model model;
  if (!model.initParam("robot_description"))
  {
    ROS_ERROR("Failed to parse urdf file");
    return -1;
  }
  
  // 设置关节状态
  std::map<std::string, double> joint_positions;
  joint_positions["head_swivel"] = 0.5;
  
  // 发布变换
  rsp.publishTransforms(joint_positions, ros::Time::now());
  
  return 0;
}
```

### 7.6.2 发布关节状态

```cpp
#include <sensor_msgs/JointState.h>

sensor_msgs::JointState joint_state;
joint_state.header.stamp = ros::Time::now();
joint_state.name.resize(3);
joint_state.position.resize(3);
joint_state.name[0] = "head_swivel";
joint_state.position[0] = 0.5;
joint_state.name[1] = "left_gripper_joint";
joint_state.position[1] = 0.0;
joint_state.name[2] = "right_gripper_joint";
joint_state.position[2] = 0.0;

joint_pub.publish(joint_state);
```

## 7.7 在Python中使用URDF与机器人状态发布器

### 7.7.1 Python实现

```python
#!/usr/bin/env python3

import rospy
import tf2_ros
import geometry_msgs.msg
import sensor_msgs.msg

def main():
    rospy.init_node('robot_state_publisher_py')
    
    # 创建发布器
    joint_pub = rospy.Publisher('joint_states', sensor_msgs.msg.JointState, queue_size=10)
    
    # 创建机器人状态发布器
    robot_state_publisher = tf2_ros.StaticTransformBroadcaster()
    
    # 设置关节状态
    joint_state = sensor_msgs.msg.JointState()
    joint_state.header.stamp = rospy.Time.now()
    joint_state.name = ['head_swivel', 'left_gripper_joint', 'right_gripper_joint']
    joint_state.position = [0.5, 0.0, 0.0]
    
    # 发布关节状态
    joint_pub.publish(joint_state)
    
    rospy.spin()

if __name__ == '__main__':
    main()
```

### 7.7.2 使用urdf_parser_py

```python
import urdf_parser_py.urdf as urdf

# 加载URDF
robot = urdf.URDF.from_xml_file('/path/to/robot.urdf')

# 访问链接
for link in robot.links:
    print(f"Link: {link.name}")
    
# 访问关节
for joint in robot.joints:
    print(f"Joint: {joint.name}, Type: {joint.type}")
```

## 7.8 导出URDF文件

### 7.8.1 从SolidWorks导出

1. 安装SolidWorks到URDF导出器
2. 在SolidWorks中创建装配体
3. 使用导出器生成URDF文件

### 7.8.2 从Blender导出

1. 在Blender中创建模型
2. 使用URDF导出插件
3. 配置关节和链接

### 7.8.3 手动创建

对于简单模型，手动创建URDF是最直接的方法：

```xml
<?xml version="1.0"?>
<robot name="my_robot">
  <!-- 定义材质 -->
  <material name="blue">
    <color rgba="0 0 0.8 1"/>
  </material>
  
  <!-- 定义链接 -->
  <link name="base_link">
    <visual>
      <geometry>
        <cylinder length="0.6" radius="0.2"/>
      </geometry>
      <material name="blue"/>
    </visual>
    <collision>
      <geometry>
        <cylinder length="0.6" radius="0.2"/>
      </geometry>
    </collision>
    <inertial>
      <mass value="10"/>
      <inertia ixx="0.4" ixy="0" ixz="0" iyy="0.4" iyz="0" izz="0.2"/>
    </inertial>
  </link>
  
  <!-- 定义关节 -->
  <joint name="base_to_head" type="continuous">
    <parent link="base_link"/>
    <child link="head"/>
    <axis xyz="0 0 1"/>
    <origin xyz="0 0 0.3"/>
    <limit lower="-1.0" upper="1.0" effort="100" velocity="1.0"/>
  </joint>
</robot>
```

## 7.9 实战案例：小鱼机器人

> 参考资料：[《动手学ROS2进阶篇》8.2RVIZ2可视化移动机器人模型](https://blog.csdn.net/qq_27865227/article/details/122810838)

### 7.9.1 URDF可视化的步骤

1. 建立机器人描述功能包
2. 建立 `urdf` 文件夹并编写 URDF 文件
3. 建立 `launch` 文件夹并编写 launch 文件
4. 修改 `setup.py` 配置，编译测试

### 7.9.2 建立功能包

```bash
ros2 pkg create fishbot_description --build-type ament_python
```

### 7.9.3 建立URDF文件

```bash
cd fishbot_description && mkdir urdf
touch fishbot_base.urdf
```

**`fishbot_base.urdf`** **内容如下：**

```xml
<?xml version="1.0"?>
<robot name="fishbot">
    <!-- base link -->
    <link name="base_link">
        <visual>
            <origin xyz="0 0 0.0" rpy="0 0 0"/>
            <geometry>
                <cylinder length="0.12" radius="0.10"/>
            </geometry>
        </visual>
    </link>

    <!-- laser link -->
    <link name="laser_link">
        <visual>
            <origin xyz="0 0 0" rpy="0 0 0"/>
            <geometry>
                <cylinder length="0.02" radius="0.02"/>
            </geometry>
            <material name="black">
                <color rgba="0.0 0.0 0.0 0.8" />
            </material>
        </visual>
    </link>

    <!-- laser joint -->
    <joint name="laser_joint" type="fixed">
        <parent link="base_link" />
        <child link="laser_link" />
        <origin xyz="0 0 0.075" />
    </joint>
</robot>
```

### 7.9.4 建立Launch文件

```bash
mkdir launch
touch display_rviz2.launch.py
```

**`display_rviz2.launch.py`** **内容如下：**

```python
import os
from launch import LaunchDescription
from launch.substitutions import LaunchConfiguration
from launch_ros.actions import Node
from launch_ros.substitutions import FindPackageShare

def generate_launch_description():
    package_name = 'fishbot_description'
    urdf_name = "fishbot_base.urdf"

    ld = LaunchDescription()
    pkg_share = FindPackageShare(package=package_name).find(package_name)
    urdf_model_path = os.path.join(pkg_share, f'urdf/{urdf_name}')

    robot_state_publisher_node = Node(
        package='robot_state_publisher',
        executable='robot_state_publisher',
        arguments=[urdf_model_path]
    )

    joint_state_publisher_node = Node(
        package='joint_state_publisher_gui',
        executable='joint_state_publisher_gui',
        name='joint_state_publisher_gui',
        arguments=[urdf_model_path]
    )

    rviz2_node = Node(
        package='rviz2',
        executable='rviz2',
        name='rviz2',
        output='screen',
    )

    ld.add_action(robot_state_publisher_node)
    ld.add_action(joint_state_publisher_node)
    ld.add_action(rviz2_node)

    return ld
```

### 7.9.5 修改 `setup.py`

在 `setup.py` 中加入以下内容：

```python
from setuptools import setup
from glob import glob
import os

package_name = 'fishbot_description'

setup(
    name=package_name,
    version='0.0.0',
    packages=[package_name],
    data_files=[
        ('share/ament_index/resource_index/packages',
         ['resource/' + package_name]),
        ('share/' + package_name, ['package.xml']),
        (os.path.join('share', package_name, 'launch'), glob('launch/*.launch.py')),
        (os.path.join('share', package_name, 'urdf'), glob('urdf/**')),
    ],
    install_requires=['setuptools'],
    zip_safe=True,
    maintainer='root',
    maintainer_email='root@todo.todo',
    description='TODO: Package description',
    license='TODO: License declaration',
    tests_require=['pytest'],
    entry_points={
        'console_scripts': [],
    },
)
```

### 7.9.6 编译与测试

```bash
colcon build
source install/setup.bash
ros2 launch fishbot_description display_rviz2.launch.py
```

运行后打开 RVIZ2，添加 `RobotModel` 模块，选择 `base_link` 和 `laser_link`，即可看到机器人模型。

![FishBot机器人模型](images/image-20250802220714-qmuqp0w.png)

![RViz2中的机器人显示](images/image-20250802220722-ypwin20.png)

### 7.9.7 TF模块查看坐标系关系

在 RVIZ2 中启用 `TF` 模块，可以查看机器人各部件之间的坐标变换关系。

![TF坐标系显示](images/image-20250802220749-wisjt8o.png)

### 7.9.8 实战练习

1. **练习1**：将机器人身体颜色改为蓝色，透明度为50%（即 `rgba="0.1 0.1 1.0 0.5"`）。
2. **练习2**：在 URDF 中添加 `imu_link`，使用 `imu_joint` 将其固定在车体上方 2cm 处，几何形状为 `box`，长宽高分别为 2cm。

![练习示例](images/image-20250802220742-gqpbbda.png)

## 总结

在本章中，我们学习了：

1. **URDF基础**：了解URDF的组成部分和语法
2. **视觉模型**：创建可在RViz中可视化的机器人模型
3. **可移动模型**：添加关节使机器人能够运动
4. **物理属性**：添加碰撞检测和惯性属性
5. **Xacro**：使用宏简化URDF文件
6. **编程接口**：在C++和Python中使用URDF
7. **导出方法**：从不同软件导出URDF文件
8. **实战案例**：完整的FishBot机器人模型开发流程

URDF是ROS机器人开发的基础，掌握这些知识将帮助您创建复杂的机器人模型并进行仿真。

## 练习

1. 创建一个简单的两轮差速驱动机器人模型
2. 为机器人添加机械臂
3. 使用Xacro重构您的URDF文件
4. 在RViz中可视化您的机器人模型
5. 使用joint_state_publisher测试关节运动
6. 完成FishBot实战案例中的两个练习

## 参考资料

- [URDF官方文档](http://wiki.ros.org/urdf)
- [Xacro官方文档](http://wiki.ros.org/xacro)
- [Robot State Publisher](http://wiki.ros.org/robot_state_publisher)
- [urdf_tutorial包](https://github.com/ros/urdf_tutorial)
