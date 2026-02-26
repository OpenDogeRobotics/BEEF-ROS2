cmake_minimum_required(VERSION 3.8)
project(tf2_demo)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# find dependencies
find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(geometry_msgs REQUIRED)
find_package(tf2 REQUIRED)
find_package(tf2_ros REQUIRED)
find_package(tf2_geometry_msgs REQUIRED)
find_package(turtlesim REQUIRED)
find_package(std_msgs REQUIRED)

# 静态变换广播器
add_executable(static_tf2_broadcaster src/static_tf2_broadcaster.cpp)
ament_target_dependencies(static_tf2_broadcaster
  rclcpp
  geometry_msgs
  tf2
  tf2_ros
)

# 动态变换广播器
add_executable(dynamic_tf2_broadcaster src/dynamic_tf2_broadcaster.cpp)
ament_target_dependencies(dynamic_tf2_broadcaster
  rclcpp
  geometry_msgs
  tf2
  tf2_ros
  turtlesim
)

# 固定帧广播器
add_executable(fixed_frame_broadcaster src/fixed_frame_broadcaster.cpp)
ament_target_dependencies(fixed_frame_broadcaster
  rclcpp
  geometry_msgs
  tf2
  tf2_ros
)

# 监听器
add_executable(tf2_listener src/tf2_listener.cpp)
ament_target_dependencies(tf2_listener
  rclcpp
  geometry_msgs
  tf2
  tf2_ros
  turtlesim
  std_msgs
)

# 安装可执行文件
install(TARGETS
  static_tf2_broadcaster
  dynamic_tf2_broadcaster
  fixed_frame_broadcaster
  tf2_listener
  DESTINATION lib/${PROJECT_NAME}
)

# 安装launch文件
install(DIRECTORY
  launch
  rviz
  DESTINATION share/${PROJECT_NAME}
)

if(BUILD_TESTING)
  find_package(ament_lint_auto REQUIRED)
  ament_lint_auto_find_test_dependencies()
endif()

ament_package() 