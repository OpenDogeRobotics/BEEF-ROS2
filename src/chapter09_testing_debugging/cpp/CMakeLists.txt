cmake_minimum_required(VERSION 3.8)
project(chapter09_testing_debugging_cpp)
find_package(rclcpp REQUIRED)
find_package(ament_cmake_gtest REQUIRED)

add_executable(debug_demo src/debug_demo.cpp)
ament_target_dependencies(debug_demo rclcpp)

install(TARGETS debug_demo DESTINATION lib/${PROJECT_NAME})

if(BUILD_TESTING)
  ament_add_gtest(${PROJECT_NAME}_tutorial_test test/tutorial_test.cpp)
endif() 