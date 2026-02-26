cmake_minimum_required(VERSION 3.8)
project(event_handling_demo)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# 查找依赖包
find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(rclpy REQUIRED)
find_package(std_msgs REQUIRED)
find_package(example_interfaces REQUIRED)
find_package(geometry_msgs REQUIRED)

# C++ 可执行文件
add_executable(event_demo_node src/event_demo_node.cpp)
ament_target_dependencies(event_demo_node rclcpp std_msgs example_interfaces)

add_executable(timer_publisher src/timer_publisher.cpp)
ament_target_dependencies(timer_publisher rclcpp std_msgs)

add_executable(service_server src/service_server.cpp)
ament_target_dependencies(service_server rclcpp example_interfaces)

add_executable(service_client src/service_client.cpp)
ament_target_dependencies(service_client rclcpp example_interfaces)

# Python 可执行文件
install(PROGRAMS
  src/event_demo_node.py
  src/timer_publisher.py
  src/service_server.py
  src/service_client.py
  DESTINATION lib/${PROJECT_NAME}
)

# 安装 C++ 可执行文件
install(TARGETS
  event_demo_node
  timer_publisher
  service_server
  service_client
  DESTINATION lib/${PROJECT_NAME}
)

# 安装 launch 文件
install(DIRECTORY
  launch
  DESTINATION share/${PROJECT_NAME}
)

if(BUILD_TESTING)
  find_package(ament_lint_auto REQUIRED)
  ament_lint_auto_find_test_dependencies()
endif()

ament_package() 