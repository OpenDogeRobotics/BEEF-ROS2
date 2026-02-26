cmake_minimum_required(VERSION 3.8)
project(gazebo_robot_sim)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# 查找依赖包
find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(geometry_msgs REQUIRED)
find_package(sensor_msgs REQUIRED)
find_package(nav_msgs REQUIRED)
find_package(tf2_ros REQUIRED)

# 包含目录
include_directories(include)

# 安装launch文件
install(DIRECTORY
  launch
  worlds
  urdf
  config
  models
  DESTINATION share/${PROJECT_NAME}
)

# 安装Python脚本
install(PROGRAMS
  scripts/robot_controller.py
  scripts/obstacle_avoider.py
  DESTINATION lib/${PROJECT_NAME}
)

# 安装资源文件
install(DIRECTORY
  resource
  DESTINATION share/${PROJECT_NAME}
)

# 安装配置文件
install(FILES
  package.xml
  DESTINATION share/${PROJECT_NAME}
)

ament_package() 