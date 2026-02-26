# gz_ros2_control_demos 项目的 CMake 构建配置文件
# 该项目提供了 Gazebo 与 ROS2 控制系统集成的演示示例

# 设置 CMake 最低版本要求
cmake_minimum_required(VERSION 3.5.0)

# 定义项目名称
project(gz_ros2_control_demos)

# 查找 ROS2 控制系统的 CMake 工具包
find_package(ros2_control_cmake REQUIRED)

# 设置编译器选项
set_compiler_options()

# 导出 Windows 符号（用于 Windows 平台兼容性）
export_windows_symbols()

# 为非 Windows 平台添加严格的编译警告选项
if(NOT WIN32)
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# 查找项目所需的 ROS2 依赖包
find_package(ament_cmake REQUIRED)          # ROS2 构建系统
find_package(control_msgs REQUIRED)         # 控制消息类型
find_package(rclcpp REQUIRED)               # ROS2 C++ 客户端库
find_package(rclcpp_action REQUIRED)        # ROS2 动作客户端库
find_package(std_msgs REQUIRED)             # 标准消息类型
find_package(geometry_msgs REQUIRED)        # 几何消息类型

# 安装项目资源文件到安装目录
install(DIRECTORY
  launch    # 启动文件目录
  config    # 配置文件目录
  sdf       # SDF 仿真描述文件目录
  urdf      # URDF 机器人模型文件目录
  worlds    # Gazebo 世界文件目录
  DESTINATION share/${PROJECT_NAME}/
)

# 构建位置控制示例可执行文件
add_executable(example_position examples/example_position.cpp)
target_link_libraries(example_position PUBLIC
  ${control_msgs_TARGETS}    # 控制消息库
  rclcpp::rclcpp            # ROS2 C++ 客户端库
  rclcpp_action::rclcpp_action  # ROS2 动作库
)

# 构建速度控制示例可执行文件（复用位置控制示例代码）
add_executable(example_velocity examples/example_position.cpp)
target_link_libraries(example_velocity PUBLIC
  ${control_msgs_TARGETS}    # 控制消息库
  rclcpp::rclcpp            # ROS2 C++ 客户端库
  rclcpp_action::rclcpp_action  # ROS2 动作库
)

# 构建力矩控制示例可执行文件（复用位置控制示例代码）
add_executable(example_effort examples/example_position.cpp)
target_link_libraries(example_effort PUBLIC
  ${control_msgs_TARGETS}    # 控制消息库
  rclcpp::rclcpp            # ROS2 C++ 客户端库
  rclcpp_action::rclcpp_action  # ROS2 动作库
)

# 构建移动机器人示例可执行文件
add_executable(example_mobile_robots examples/example_mobile_robots.cpp)
target_link_libraries(example_mobile_robots
  rclcpp::rclcpp            # ROS2 C++ 客户端库
  ${geometry_msgs_TARGETS}  # 几何消息库
)

# 构建夹爪控制示例可执行文件
add_executable(example_gripper examples/example_gripper.cpp)
target_link_libraries(example_gripper PUBLIC
  ${std_msgs_TARGETS}  # 标准消息库
  rclcpp::rclcpp      # ROS2 C++ 客户端库
)

# 如果启用了测试构建，则配置代码检查工具
if(BUILD_TESTING)
  find_package(ament_lint_auto REQUIRED)
  # 自动查找并配置测试依赖
  ament_lint_auto_find_test_dependencies()
endif()

# 安装所有构建的可执行文件到系统库目录
install(
  TARGETS
    example_position      # 位置控制示例
    example_velocity      # 速度控制示例
    example_effort        # 力矩控制示例
    example_mobile_robots # 移动机器人示例
    example_gripper       # 夹爪控制示例
  DESTINATION
    lib/${PROJECT_NAME}   # 安装到项目库目录
)

# 完成 ament 包配置
ament_package()
