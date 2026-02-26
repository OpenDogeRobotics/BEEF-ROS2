# 第10章：RViz 用户指南

## 目标  
掌握 RViz 的核心功能与使用方法，能够熟练配置可视化环境、操作视图、使用工具，并了解自定义显示插件和面板的开发流程。

**教程级别:** 中级  
**时间:** 45 分钟

## 目录
- [背景介绍](#背景介绍)
- [安装与启动](#安装与启动)
- [RViz主界面](#rviz主界面)
- [显示管理](#显示管理)
- [配置管理](#配置管理)
- [视图面板](#视图面板)
- [坐标框架](#坐标框架)
- [常用工具](#常用工具)
- [时间面板](#时间面板)
- [标记显示类型](#标记显示类型)
- [自定义RViz显示插件开发](#自定义rviz显示插件开发)
- [自定义RViz面板开发](#自定义rviz面板开发)
- [总结](#总结)

### 1. 背景介绍  
RViz 是 ROS2（机器人操作系统）中一款强大的 3D 可视化工具，用于实时展示机器人的传感器数据、状态信息、环境地图等，是机器人开发与调试的核心工具之一。其核心功能是将 ROS2 话题（Topic）中的数据以直观的 3D 或 2D 形式呈现，帮助开发者理解机器人的运行状态。

RViz 是机器人操作系统 (ROS) 框架的 3D 可视化工具，允许开发者以图形化方式查看和交互机器人数据。

### 2. 安装与启动  

#### 安装 RViz  
根据操作系统，参考 [ROS2 官方安装指南](https://docs.ros.org/en/rolling/Installation.html) 安装 `rviz2` 包。通常在完整的 ROS2 安装中已包含 RViz，可通过以下命令确认：  
```bash
sudo apt install ros-<distro>-rviz2  # <distro> 替换为你的 ROS2 发行版（如 rolling、humble）
```

#### 启动 RViz  
启动前需先加载 ROS2 环境：  
```bash
source /opt/ros/<distro>/setup.bash  # 替换为你的 ROS2 发行版
```  
然后启动 RViz：  
```bash
ros2 run rviz2 rviz2
```  

### 3. RViz主界面

当 RViz 首次启动时，您将看到以下窗口：

![初始启动界面](image/initial_startup.png)

中间的大黑窗口是 3D 视图（由于没有内容可显示，目前为空）。  
左侧是显示列表，将展示您加载的所有显示内容。  
目前仅包含全局选项和一个网格（稍后会介绍）。  
右侧是其他面板，如下所述。

### 4. 显示管理  
"显示（Display）"是 RViz 中可视化数据的核心单元，用于将特定类型的 ROS2 话题数据以图形化方式呈现（如激光扫描、点云、机器人模型等）。

#### 添加新显示  
1. 点击窗口底部的 **Add** 按钮（如图 `add-button.png` 所示），弹出"添加显示"对话框（如图 `add-display-dialog.png`）。  
2. 左侧列表选择显示类型（对应需要可视化的数据类型，如 `LaserScan`、`PointCloud2`）。  
3. 中间文本框显示该类型的描述，右侧输入唯一名称（如多个激光雷达可命名为"激光雷达-底座""激光雷达-头部"）。  
4. 点击 **OK** 完成添加。

![添加按钮](image/add-button.png)

![添加显示对话框](image/add-display-dialog.png)

#### 显示属性  
每个显示都有自定义属性（如图 `display-properties.png` 所示），例如：  
- 话题（Topic）：指定需要可视化的 ROS2 话题名称。  
- 颜色（Color）：设置可视化元素的颜色。  
- 尺寸（Size）：调整点、线等元素的大小。  
属性可根据需求实时修改，即时生效。

![显示属性](image/display-properties.png)

#### 显示状态  
每个显示的状态通过标题背景色和"状态"类别指示（如图 `display-status.png`），包括：  
- **正常（Ok）**：绿色，数据可视化正常。  
- **警告（Warn）**：黄色，如数据更新频率低。  
- **错误（Error）**：红色，如话题未连接、坐标转换失败。  
- **已禁用（Disabled）**：灰色，显示被手动关闭。  
展开"状态"类别可查看具体信息（如错误原因）。

![显示状态](image/display-status.png)

#### 内置显示类型  
RViz 支持多种常用数据类型的可视化，下表列出核心类型：  

| 显示类型         | 描述                                  | 所用消息类型                                  |  
|------------------|---------------------------------------|-----------------------------------------------|  
| Axes             | 显示坐标系坐标轴                      | -                                             |  
| Laser Scan       | 可视化激光雷达扫描数据                | `sensor_msgs/msg/LaserScan`                   |  
| PointCloud2      | 可视化三维点云数据                    | `sensor_msgs/msg/PointCloud2`                 |  
| RobotModel       | 显示机器人模型（基于 TF 变换）        | -                                             |  
| TF               | 显示 TF 变换树（坐标关系）            | -                                             |  
| Map              | 显示导航地图                          | `nav_msgs/msg/OccupancyGrid`                  |  
| Marker           | 显示自定义图形（如立方体、箭头）      | `visualization_msgs/msg/Marker`               |  
| Pose             | 显示位姿（箭头或坐标轴形式）          | `geometry_msgs/msg/PoseStamped`               |  
| 力矩             | 显示机器人每个旋转关节的力矩          | `sensor_msgs/msg/JointStates`                 |
| 相机             | 从相机的视角创建一个新的渲染窗口      | `sensor_msgs/msg/Image`, `sensor_msgs/msg/CameraInfo` |
| 网格             | 沿平面显示 2D 或 3D 网格              | -                                             |
| 网格单元         | 绘制网格中的单元                      | `nav_msgs/msg/GridCells`                      |
| 图像             | 创建一个带有图像的新渲染窗口          | `sensor_msgs/msg/Image`                       |
| 交互式标记       | 显示交互式标记服务器的 3D 对象        | `visualization_msgs/msg/InteractiveMarker`    |
| 路径             | 显示导航路径                          | `nav_msgs/msg/Path`                           |
| 点               | 将点绘制为小圆球                      | `geometry_msgs/msg/PointStamped`              |
| 位姿数组         | 为位姿数组中的每个位姿绘制箭头        | `geometry_msgs/msg/PoseArray`                 |
| 多边形           | 绘制多边形的轮廓线                    | `geometry_msgs/msg/Polygon`                   |
| 里程计           | 随时间累积里程计位姿                  | `nav_msgs/msg/Odometry`                       |
| 距离             | 显示距离传感器测量范围的锥体          | `sensor_msgs/msg/Range`                       |
| 力矩             | 将力矩绘制为箭头                      | `geometry_msgs/msg/WrenchStamped`             |
| 速度             | 将速度绘制为箭头                      | `geometry_msgs/msg/TwistStamped`              |

### 5. 配置管理  
RViz 支持保存和加载配置，以适应不同场景（如机器人调试、导航测试）。配置包含：  
- 所有显示及其属性  
- 工具属性  
- 3D 视图的视点和设置  

#### 保存配置  
点击菜单栏 **File → Save Config As**，选择路径保存（`.rviz` 格式）。  

#### 加载配置  
点击菜单栏 **File → Open Config**，选择已保存的 `.rviz` 文件。  

### 6. 视图面板  
视图面板用于控制 3D 视图中的相机，支持多种相机类型（如图 `camera-types.png`），不同类型对应不同的控制方式和投影模式（正交/透视）。

![相机类型](image/camera-types.png)

#### 轨道摄像机（默认）  
围绕焦点旋转，始终注视焦点（焦点显示为小圆盘，如图 `focal-point.png`）。  
- 鼠标左键：拖动 → 围绕焦点旋转。  
- 鼠标中键：拖动 → 沿相机平面移动焦点。  
- 鼠标右键：上拖 → 放大；下拖 → 缩小。  
- 滚轮：缩放焦点。

![焦点](image/focal-point.png)

#### FPS（第一人称）相机  
模拟第一人称视角，操作类似游戏视角。  
- 鼠标左键：拖动 → 旋转视角；按住 `Ctrl` 点击 → 聚焦目标。  
- 鼠标中键：拖动 → 沿平面移动。  
- 鼠标右键：上拖 → 前进；下拖 → 后退。  
- 滚轮：前进/后退。

#### 其他相机类型  
- **自上而下的正交**：沿 Z 轴俯视，无透视效果（物体大小与距离无关）。  
  - 左键：拖动 → 绕 Z 轴旋转；中键：拖动 → 平移；右键/滚轮：缩放。  
- **XY 轨道**：类似轨道相机，但焦点限制在 XY 平面。  
- **第三人称跟随者**：固定朝向目标框架，目标旋转时相机同步转动（适合跟踪移动机器人）。  

#### 自定义视图  
可保存多个命名视图（包含相机类型、目标框架、姿势）：  
1. 调整到所需视角后，点击视图面板的 **Save** 按钮。  
2. 输入名称，后续可通过下拉菜单切换。

![视图](image/views.png)

### 7. 坐标框架  
RViz 依赖 TF2 变换系统将数据从原始坐标系转换到可视化坐标系，核心是 **固定框架** 和 **目标框架**。

#### 固定框架（Fixed Frame）  
- 定义"世界坐标系"，通常为 `map` 或 `world`（不随机器人移动）。  
- 若错误设置为机器人底座（如 `base_link`），所有历史数据会相对机器人固定，导致可视化错误。  
- 更改固定框架后，已显示数据会被清除（需重新接收数据）。

#### 目标框架（Target Frame）  
- 相机视角的参考坐标系。  
  - 若为 `map`：机器人在地图中移动，视角固定。  
  - 若为 `base_link`：机器人位置固定，地图等元素相对移动。  

### 8. 常用工具  
工具栏包含多种交互工具（如图 `tool.png`），可通过快捷键快速切换，功能如下：  

![工具](image/tool.png)

| 工具名称         | 功能描述                                  | 快捷键 |  
|------------------|-------------------------------------------|--------|  
| 交互（Interact） | 点击选择对象，支持移动、编辑属性          | `i`    |  
| 移动相机         | 控制相机视角（默认工具）                  | `m`    |  
| 选择（Select）   | 单点或框选对象，按 `f` 聚焦选中对象       | `s`    |  
| 对焦相机         | 点击位置聚焦相机（不改变位置）            | `c`    |  
| 测量（Measure）  | 测量两点距离（仅对渲染对象有效）          | `n`    |  
| 2D 姿势估计      | 在地面点击并拖动设置机器人初始位姿（发送到 `initialpose` 话题） | `p`    |  
| 2D 导航目标      | 点击设置导航目标（发送到 `goal_pose` 话题） | `g`    |  
| 发布点           | 点击对象发布三维坐标（发送到 `clicked_point` 话题） | `u`    |  

#### 选择工具
选择工具允许您选择 3D 视图中显示的项。它支持单点选择以及点击/拖动框选择。您可以使用 Shift 键添加到选择，使用 Ctrl 键从选择中移除。

![选择高亮](image/selection_highlight.png)

![选择已选](image/selection_selected.png)

#### 测量工具
使用测量工具，您可以测量可视化工具中两点之间的距离。激活工具后的第一次点击设置起点，第二次点击设置终点。结果距离将显示在 RViz 窗口底部。

![测量](image/measure.png)

#### 2D 位姿估计
此工具允许您设置初始位姿以种子定位系统（发送到 `initialpose` ROS 主题）。点击地面平面上的位置并拖动以选择方向。

![设置位姿](image/set_pose.png)

### 9. 时间面板  
主要用于仿真环境，显示 ROS 仿真时间与真实时间（挂钟时间）的对比（如图 `time.png`）。  
- 可点击 **Reset** 清除所有显示数据和 TF 缓存。  
- 非仿真场景可关闭（节省空间）。

![时间](image/time.png)

### 10. 标记显示类型

标记显示功能允许通过发送 `visualization_msgs/msg/Marker` 或 `visualization_msgs/msg/MarkerArray` 消息，以编程方式向3D视图添加各种基本形状。

![marker_overview](image/marker_overview.png)

#### 标记消息示例用法（C++）

首先创建一个简单的发布者节点，从 `visualization_messages` 包向 `visualization_marker` 主题发布 `Marker` 消息：

```c++
auto marker_pub = node->create_publisher<visualization_msgs::msg::Marker>("visualization_marker", 1);
```

之后只需填充一个 `visualization_msgs/msg/Marker`消息并发布它：

```c++
visualization_msgs::msg::Marker marker;

marker.header.frame_id = "/my_frame";
marker.header.stamp = rclcpp::Clock().now();

marker.ns = "basic_shapes";
marker.id = 0;

marker.type = visualization_msgs::msg::Marker::SPHERE;

marker.action = visualization_msgs::msg::Marker::ADD;

marker.pose.position.x = 0;
marker.pose.position.y = 0;
marker.pose.position.z = 0;
marker.pose.orientation.x = 0.0;
marker.pose.orientation.y = 0.0;
marker.pose.orientation.z = 0.0;
marker.pose.orientation.w = 1.0;

marker.scale.x = 1.0;
marker.scale.y = 1.0;
marker.scale.z = 1.0;

marker.color.r = 0.0f;
marker.color.g = 1.0f;
marker.color.b = 0.0f;
marker.color.a = 1.0;   // 别忘了设置alpha值！

// 仅在使用MESH_RESOURCE标记类型时：
marker.mesh_resource = "package://pr2_description/meshes/base_v0/base.dae";

marker.lifetime = rclcpp::Duration::from_nanoseconds(0);

marker_pub->publish(marker);
```

#### 标记对象类型

##### 3.1 箭头 (ARROW=0)

![ArrowMarker](image/ArrowMarker.png)

箭头类型提供两种不同的方式来指定箭头的开始/结束位置：

- `位置/方向`: 枢轴点位于其尾部的尖端。恒等方向指向+X轴。`scale.x`是箭头长度，`scale.y`是箭头宽度，`scale.z`是箭头高度。
- `起点/终点`: 也可以使用points成员为箭头指定起点/终点。如果将点放入points成员，它将假定您希望以这种方式操作。索引0的点假定为起点，索引1的点假定为终点。`scale.x`是轴直径，`scale.y`是头部直径。如果`scale.z`不为零，则指定头部长度。

##### 3.2 立方体 (CUBE=1)

![CubeMarker](image/CubeMarker.png)

枢轴点位于立方体的中心。

##### 3.3 球体 (SPHERE=2)

![SphereMarker](image/SphereMarker.png)

枢轴点位于球体的中心。`scale.x`是x方向的直径，`scale.y`是y方向的直径，`scale.z`是z方向的直径。通过将这些设置为不同的值，可以得到椭球体而不是球体。

##### 3.4 圆柱体 (CYLINDER=3)

![CylinderMarker](image/CylinderMarker.png)

枢轴点位于圆柱体的中心。`scale.x`是x方向的直径，`scale.y`是y方向的直径，通过将这些设置为不同的值，可以得到椭圆而不是圆。使用`scale.z`指定高度。

##### 3.5 线条带 (LINE_STRIP=4)

![LineStripMarker](image/LineStripMarker.png)

线条带使用 `visualization_msgs/msg/Marker` 消息的points成员。它将在每两个连续点之间绘制一条线，因此0-1、1-2、2-3、3-4、4-5...线条带对缩放也有特殊处理：仅使用`scale.x`，它控制线段的宽度。

##### 3.6 线列表 (LINE_LIST=5)

![LineListMarker](image/LineListMarker.png)

线列表使用 `visualization_msgs/msg/Marker` 消息的points成员。它将在每对点之间绘制一条线，因此0-1、2-3、4-5...线列表对缩放也有特殊处理：仅使用`scale.x`，它控制线段的宽度。

##### 3.7 立方体列表 (CUBE_LIST=6)

![CubeListMarker](image/CubeListMarker.png)

立方体列表是具有相同属性（除位置外）的立方体列表。使用此对象类型而不是 `visualization_msgs/msg/MarkerArray` 允许RViz批量渲染，这使它们的渲染速度更快。

##### 3.8 球体列表 (SPHERE_LIST=7)

![SphereListMarker](image/SphereListMarker.png)

球体列表是具有相同属性（除位置外）的球体列表。使用此对象类型而不是 `visualization_msgs/msg/MarkerArray` 允许RViz批量渲染，这使它们的渲染速度更快。

##### 3.9 点 (POINTS=8)

![PointsMarker](image/PointsMarker.png)

使用 `visualization_msgs/msg/Marker` 消息的`points`成员。`Points`对缩放有特殊处理：`scale.x`是点宽度，`scale.y`是点高度。

##### 3.10 面向视图的文本 (TEXT_VIEW_FACING=9)

![text_view_facing_marker](image/text_view_facing_marker.png)

此标记在世界中的3D位置显示文本。文本始终以正确的方向显示，以便RViZ用户查看包含的文本。使用标记中的`text`字段。仅使用`scale.z`。`scale.z`指定大写字母"A"的高度。

##### 3.11 网格资源 (MESH_RESOURCE=10)

![mesh_resource_marker](image/mesh_resource_marker.png)

使用标记中的`mesh_resource`字段。可以是RViz支持的任何网格类型（1.0中的二进制`.stl`或Ogre `.mesh`，1.1中增加了COLLADA（`.dae`））。格式是`resource_retriever`使用的URI形式，包括`package://`语法。

网格及其使用的示例：

```c++
marker.type = visualization_msgs::msg::Marker::MESH_RESOURCE;
marker.mesh_resource = "package://pr2_description/meshes/base_v0/base.dae";
```

##### 3.12 三角形列表 (TRIANGLE_LIST=11)

![triangle_list_marker](image/triangle_list_marker.png)

使用points成员和可选的colors成员。每三个点被视为一个三角形，因此索引0-1-2、3-4-5等。

### 11. 自定义RViz显示插件开发

当现有显示类型不满足需求时，可开发自定义插件。以下是开发步骤：

#### 准备工作  
- 依赖包：`pluginlib`、`rviz_common`、`rviz_rendering`，以及自定义消息包（如 `rviz_plugin_tutorial_msgs`）。  
- 示例消息：`Point2D.msg`（包含 `std_msgs/Header header`、`float64 x`、`float64 y`）。

#### 步骤 1：创建显示类  
- **头文件（point_display.hpp）**：继承 `rviz_common::MessageFilterDisplay`，声明 `processMessage` 和 `onInitialize` 方法，添加 `Q_OBJECT` 宏（用于 Qt 交互）。  
  ```cpp
  #ifndef RVIZ_PLUGIN_TUTORIAL__POINT_DISPLAY_HPP_
  #define RVIZ_PLUGIN_TUTORIAL__POINT_DISPLAY_HPP_
  #include <rviz_common/message_filter_display.hpp>
  #include <rviz_plugin_tutorial_msgs/msg/point2_d.hpp>
  #include <rviz_rendering/objects/shape.hpp>

  namespace rviz_plugin_tutorial {
  class PointDisplay : public rviz_common::MessageFilterDisplay<rviz_plugin_tutorial_msgs::msg::Point2D> {
    Q_OBJECT
  protected:
    void processMessage(const rviz_plugin_tutorial_msgs::msg::Point2D::ConstSharedPtr msg) override;
    void onInitialize() override;
  private:
    std::unique_ptr<rviz_rendering::Shape> point_shape_;
  };
  }  // namespace rviz_plugin_tutorial
  #endif
  ```  

- **源文件（point_display.cpp）**：实现初始化和消息处理逻辑，注册插件。  
  ```cpp
  #include <rviz_plugin_tutorial/point_display.hpp>
  #include <rviz_common/logging.hpp>
  #include <pluginlib/class_list_macros.hpp>

  namespace rviz_plugin_tutorial {
  void PointDisplay::onInitialize() {
    MFDClass::onInitialize();
    point_shape_ = std::make_unique<rviz_rendering::Shape>(rviz_rendering::Shape::Cube, scene_manager_, scene_node_);
  }

  void PointDisplay::processMessage(const rviz_plugin_tutorial_msgs::msg::Point2D::ConstSharedPtr msg) {
    Ogre::Vector3 position;
    Ogre::Quaternion orientation;
    if (!context_->getFrameManager()->getTransform(msg->header, position, orientation)) {
      RVIZ_COMMON_LOG_DEBUG_STREAM("Transform failed from " << msg->header.frame_id << " to " << fixed_frame_);
      return;
    }
    scene_node_->setPosition(position);
    scene_node_->setOrientation(orientation);
    point_shape_->setPosition(Ogre::Vector3(msg->x, msg->y, 0));
  }
  }  // namespace rviz_plugin_tutorial

  PLUGINLIB_EXPORT_CLASS(rviz_plugin_tutorial::PointDisplay, rviz_common::Display)
  ```  

#### 步骤 2：配置文件  
- **package.xml**：添加依赖  
  ```xml
  <depend>pluginlib</depend>
  <depend>rviz_common</depend>
  <depend>rviz_rendering</depend>
  <depend>rviz_plugin_tutorial_msgs</depend>
  ```  

- **rviz_common_plugins.xml**：声明插件  
  ```xml
  <library path="point_display">
    <class type="rviz_plugin_tutorial::PointDisplay" base_class_type="rviz_common::Display">
      <description>可视化 Point2D 消息</description>
      <message_type>rviz_plugin_tutorial_msgs/msg/Point2D</message_type>
    </class>
  </library>
  ```  

- **CMakeLists.txt**：编译配置  
  ```cmake
  find_package(ament_cmake_ros REQUIRED)
  find_package(pluginlib REQUIRED)
  find_package(rviz_common REQUIRED)
  find_package(rviz_rendering REQUIRED)
  find_package(rviz_plugin_tutorial_msgs REQUIRED)

  set(CMAKE_AUTOMOC ON)
  qt5_wrap_cpp(MOC_FILES include/rviz_plugin_tutorial/point_display.hpp)

  add_library(point_display src/point_display.cpp ${MOC_FILES})
  ament_target_dependencies(point_display pluginlib rviz_common rviz_rendering rviz_plugin_tutorial_msgs)
  install(TARGETS point_display DESTINATION lib)
  install(FILES rviz_common_plugins.xml DESTINATION share/${PROJECT_NAME})
  pluginlib_export_plugin_description_file(rviz_common rviz_common_plugins.xml)
  ```  

#### 步骤 3：测试插件  
1. 编译后启动 RViz：`rviz2`。  
2. 点击 **Add → By display type → rviz_plugin_tutorial → PointDisplay** 添加自定义显示。  
3. 在属性中设置话题（如 `/point`），发布测试消息：  
   ```bash
   ros2 topic pub /point rviz_plugin_tutorial_msgs/msg/Point2D "{header: {frame_id: map}, x: 1.0, y: 2.0}" -r 1
   ```  
   此时 3D 视图中会显示一个立方体（代表 Point2D 坐标）。

#### 步骤 4：扩展功能（可选）  
- 添加属性（如颜色、尺寸）：通过 `rviz_common::properties::ColorProperty` 等类实现，关联 Qt 信号槽更新可视化效果。  
- 添加图标和描述：在 `rviz_common_plugins.xml` 中完善描述，添加 `icons/classes/Point2D.png` 图标并安装。

### 12. 自定义RViz面板开发

本教程面向希望在RViz环境中处理二维数据展示或交互的用户。通过本教程您将学习在RViz中实现以下功能：

* 在RViz中创建新的QT面板  
* 创建可监控ROS话题消息并在面板中显示的订阅器  
* 实现按钮点击发布ROS话题消息的发布器  

#### 基础代码模板

**demo_panel.hpp** 内容如下：

```cpp  
#ifndef RVIZ_PANEL_TUTORIAL__DEMO_PANEL_HPP_  
#define RVIZ_PANEL_TUTORIAL__DEMO_PANEL_HPP_  

#include <rviz_common/panel.hpp>  

namespace rviz_panel_tutorial  
{  
class DemoPanel  
  : public rviz_common::Panel  
{  
  Q_OBJECT  
public:  
  explicit DemoPanel(QWidget * parent = 0);  
  ~DemoPanel() override;  
};  
}  // namespace rviz_panel_tutorial  

#endif  // RVIZ_PANEL_TUTORIAL__DEMO_PANEL_HPP_  
```

**demo_panel.cpp** 内容如下：

```cpp  
#include <rviz_panel_tutorial/demo_panel.hpp>  

namespace rviz_panel_tutorial  
{  
DemoPanel::DemoPanel(QWidget* parent) : Panel(parent)  
{  
}  

DemoPanel::~DemoPanel() = default;  
}  // namespace rviz_panel_tutorial  

#include <pluginlib/class_list_macros.hpp>  
PLUGINLIB_EXPORT_CLASS(rviz_panel_tutorial::DemoPanel, rviz_common::Panel)  
```

#### 配置文件

**package.xml** 需包含：
```xml  
<depend>pluginlib</depend>  
<depend>rviz_common</depend>  
```

**rviz_common_plugins.xml** 配置：
```xml  
<library path="demo_panel">  
  <class type="rviz_panel_tutorial::DemoPanel" base_class_type="rviz_common::Panel">  
    <description></description>  
  </class>  
</library>  
```

#### CMake配置
在CMakeLists.txt中添加：

```cmake  
find_package(ament_cmake_ros REQUIRED)  
find_package(pluginlib REQUIRED)  
find_package(rviz_common REQUIRED)  

set(CMAKE_AUTOMOC ON)  
qt5_wrap_cpp(MOC_FILES  
  include/rviz_panel_tutorial/demo_panel.hpp  
)  

add_library(demo_panel src/demo_panel.cpp ${MOC_FILES})  
target_include_directories(demo_panel PUBLIC  
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>  
  $<INSTALL_INTERFACE:include>  
)  
target_link_libraries(demo_panel PUBLIC  
  pluginlib::pluginlib  
  rviz_common::rviz_common  
)  
install(TARGETS demo_panel  
        EXPORT export_rviz_panel_tutorial  
        ARCHIVE DESTINATION lib  
        LIBRARY DESTINATION lib  
        RUNTIME DESTINATION bin  
)  
install(DIRECTORY include/  
        DESTINATION include  
)  
install(FILES rviz_common_plugins.xml  
        DESTINATION share/${PROJECT_NAME}  
)  
ament_export_include_directories(include)  
ament_export_targets(export_rviz_panel_tutorial)  
pluginlib_export_plugin_description_file(rviz_common rviz_common_plugins.xml)  
```

#### 功能测试
编译后运行`rviz2`，通过顶部菜单栏"Panels"→"Add New Panel"添加面板：

![添加面板对话框](image/Select0.png)

创建后的面板仅显示标题栏：

![初始面板效果](image/RViz0.png)

#### 面板功能实现
我们将实现：
- 通过订阅器显示ROS话题`/input`的String消息  
- 通过按钮点击向`/output`话题发布消息  

**demo_panel.hpp** 新增内容：

```cpp  
#include <rviz_common/ros_integration/ros_node_abstraction_iface.hpp>  
#include <std_msgs/msg/string.hpp>  
#include <QLabel>  
#include <QPushButton>  

// 类成员新增  
void onInitialize() override;  

std::shared_ptr<rviz_common::ros_integration::RosNodeAbstractionIface> node_ptr_;  
rclcpp::Publisher<std_msgs::msg::String>::SharedPtr publisher_;  
rclcpp::Subscription<std_msgs::msg::String>::SharedPtr subscription_;  

void topicCallback(const std_msgs::msg::String & msg);  

QLabel* label_;  
QPushButton* button_;  

private Q_SLOTS:  
  void buttonActivated();  
```

**demo_panel.cpp** 完整实现：

```cpp  
// 构造函数新增  
const auto layout = new QVBoxLayout(this);  
label_ = new QLabel("[no data]");  
button_ = new QPushButton("GO!");  
layout->addWidget(label_);  
layout->addWidget(button_);  
QObject::connect(button_, &QPushButton::released, this, &DemoPanel::buttonActivated);  

// ROS初始化  
void DemoPanel::onInitialize()  
{  
  node_ptr_ = getDisplayContext()->getRosNodeAbstraction().lock();  
  rclcpp::Node::SharedPtr node = node_ptr_->get_raw_node();  
  publisher_ = node->create_publisher<std_msgs::msg::String>("/output", 10);  
  subscription_ = node->create_subscription<std_msgs::msg::String>("/input", 10,  
    std::bind(&DemoPanel::topicCallback, this, std::placeholders::_1));  
}  

// 回调函数  
void DemoPanel::topicCallback(const std_msgs::msg::String & msg)  
{  
  label_->setText(QString(msg.data.c_str()));  
}  

void DemoPanel::buttonActivated()  
{  
  auto message = std_msgs::msg::String();  
  message.data = "Button clicked!";  
  publisher_->publish(message);  
}  
```

#### ROS联调测试
运行RViz后可见带按钮的面板：

![带控件面板](image/RViz1.png)

通过命令测试消息接收：
```bash  
ros2 topic pub /input std_msgs/msg/String "{data: 'Please be kind.'}"  
```

![消息显示效果](image/RViz2.png)

通过命令监听按钮发布消息：
```bash  
ros2 topic echo /output  
```

#### 界面优化

1. 在`rviz_common_plugins.xml`中添加描述  
2. 添加图标文件`icons/classes/DemoPanel.png`  
3. CMake安装配置：
```cmake  
install(FILES icons/classes/DemoPanel.png  
        DESTINATION share/${PROJECT_NAME}/icons/classes  
)  
```

优化后的效果：

![带图标的面板选择对话框](image/Select1.png)

![带图标的运行面板](image/RViz3.png)

### 13. 总结  
本教程涵盖了 RViz 的核心功能：显示管理、视图控制、坐标框架、工具使用，以及自定义插件和面板开发。通过实践这些内容，可高效利用 RViz 进行机器人数据可视化与调试。

RViz 作为 ROS2 生态系统中不可或缺的可视化工具，为机器人开发者提供了强大的数据展示和交互能力。掌握 RViz 的使用和扩展开发，将大大提升机器人系统的调试效率和开发体验。