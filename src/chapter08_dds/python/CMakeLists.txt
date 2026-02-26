cmake_minimum_required(VERSION 3.8)
project(dds_demo)
find_package(ament_cmake REQUIRED)
find_package(ament_cmake_python REQUIRED)
ament_python_install_package(dds_demo src)
install(PROGRAMS
  src/performance_publisher.py
  src/performance_subscriber.py
  src/qos_demo.py
  DESTINATION lib/dds_demo)
install(DIRECTORY launch/
  DESTINATION share/${PROJECT_NAME}/launch)
ament_package()
