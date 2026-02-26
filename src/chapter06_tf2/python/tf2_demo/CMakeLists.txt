cmake_minimum_required(VERSION 3.5)
project(tf2_demo_python)
find_package(ament_cmake REQUIRED)
find_package(rclpy REQUIRED)
find_package(geometry_msgs REQUIRED)
find_package(tf2_ros REQUIRED)
find_package(turtlesim REQUIRED)
find_package(std_msgs REQUIRED)
install(
  PROGRAMS
    src/static_tf2_broadcaster.py
    src/dynamic_tf2_broadcaster.py
    src/fixed_frame_broadcaster.py
    src/tf2_listener.py
  DESTINATION lib/${PROJECT_NAME}
)
ament_package() 