cmake_minimum_required(VERSION 3.8)
project(cpp_interface_demo)
find_package(rclcpp REQUIRED)
find_package(rclcpp_action REQUIRED)
find_package(custom_interfaces REQUIRED)

add_executable(student_publisher src/student_publisher.cpp)
ament_target_dependencies(student_publisher rclcpp custom_interfaces)

add_executable(student_subscriber src/student_subscriber.cpp)
ament_target_dependencies(student_subscriber rclcpp custom_interfaces)

add_executable(add_server src/add_two_ints_server.cpp)
ament_target_dependencies(add_server rclcpp custom_interfaces)

add_executable(add_client src/add_two_ints_client.cpp)
ament_target_dependencies(add_client rclcpp custom_interfaces)

add_executable(count_server src/count_until_server.cpp)
ament_target_dependencies(count_server rclcpp rclcpp_action custom_interfaces)

add_executable(count_client src/count_until_client.cpp)
ament_target_dependencies(count_client rclcpp rclcpp_action custom_interfaces)

install(TARGETS
  student_publisher
  student_subscriber
  add_server
  add_client
  count_server
  count_client
  DESTINATION lib/${PROJECT_NAME}
)

install(DIRECTORY launch DESTINATION share/${PROJECT_NAME}/) 