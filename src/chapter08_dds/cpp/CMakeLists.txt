cmake_minimum_required(VERSION 3.8)
project(dds_demo)

if(NOT CMAKE_CXX_STANDARD)
  set(CMAKE_CXX_STANDARD 14)
endif()

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(std_msgs REQUIRED)
find_package(example_interfaces REQUIRED)

add_executable(sync_async_writer src/sync_async_writer.cpp)
ament_target_dependencies(sync_async_writer rclcpp std_msgs)

add_executable(sync_async_reader src/sync_async_reader.cpp)
ament_target_dependencies(sync_async_reader rclcpp std_msgs)

add_executable(ping_service src/ping_service.cpp)
ament_target_dependencies(ping_service rclcpp example_interfaces)

add_executable(ping_client src/ping_client.cpp)
ament_target_dependencies(ping_client rclcpp example_interfaces)

install(TARGETS
  sync_async_writer
  sync_async_reader
  ping_service
  ping_client
  DESTINATION lib/${PROJECT_NAME})

install(DIRECTORY config/
  DESTINATION share/${PROJECT_NAME}/config)

install(DIRECTORY launch/
  DESTINATION share/${PROJECT_NAME}/launch)

ament_package()
