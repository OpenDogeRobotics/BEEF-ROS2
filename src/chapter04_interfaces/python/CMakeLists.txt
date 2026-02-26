cmake_minimum_required(VERSION 3.5)
project(chapter04_interfaces_python)
find_package(ament_cmake REQUIRED)
find_package(rclpy REQUIRED)
find_package(std_msgs REQUIRED)
find_package(chapter04_interfaces_cpp REQUIRED)
install(
  PROGRAMS
    src/student_publisher.py
    src/student_subscriber.py
    src/add_two_ints_server.py
    src/add_two_ints_client.py
    src/count_until_server.py
    src/count_until_client.py
  DESTINATION lib/${PROJECT_NAME}
)
ament_package() 