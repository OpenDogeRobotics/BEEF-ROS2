cmake_minimum_required(VERSION 3.5)
project(chapter09_testing_debugging_python)
find_package(ament_cmake REQUIRED)
find_package(rclpy REQUIRED)
install(
  PROGRAMS
    src/debug_demo.py
  DESTINATION lib/${PROJECT_NAME}
)
ament_package() 