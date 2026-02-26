cmake_minimum_required(VERSION 3.5)
project(rosbag2_python_demo)
find_package(ament_cmake REQUIRED)
find_package(rclpy REQUIRED)
install(PROGRAMS
  src/read_bag.py
  src/record_bag.py
  DESTINATION lib/${PROJECT_NAME}
)
install(DIRECTORY launch DESTINATION share/${PROJECT_NAME}/)
ament_package() 