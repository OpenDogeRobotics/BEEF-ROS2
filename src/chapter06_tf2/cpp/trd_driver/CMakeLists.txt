cmake_minimum_required(VERSION 3.8)
project(trd_driver)

# 查找依赖包
find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(std_msgs REQUIRED)

# 添加可执行文件
add_executable(hello_world_node src/hello_world_node.cpp)
# 链接库
target_link_libraries(hello_world_node ${rclcpp_LIBRARIES})
# 添加依赖
ament_target_dependencies(hello_world_node rclcpp)

add_executable(talker_node src/talker_node.cpp)
target_link_libraries(talker_node ${rclcpp_LIBRARIES})
ament_target_dependencies(talker_node rclcpp std_msgs)

add_executable(listener_node src/listener_node.cpp)
target_link_libraries(listener_node ${rclcpp_LIBRARIES})
ament_target_dependencies(listener_node rclcpp std_msgs)

# 安装可执行文件
install(TARGETS
  hello_world_node
  talker_node
  listener_node
  DESTINATION lib/${PROJECT_NAME}
)

ament_package()