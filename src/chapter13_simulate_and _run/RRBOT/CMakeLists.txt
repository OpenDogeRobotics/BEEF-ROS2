cmake_minimum_required(VERSION 3.16)  # 设置CMake的最低版本要求为3.16
project(ros2_control_demo_example_1 LANGUAGES CXX)  # 定义项目名称和支持的语言(C++)

find_package(ros2_control_cmake REQUIRED)  # 查找并加载ros2_control_cmake包
set_compiler_options()  # 设置编译器选项（来自ros2_control_cmake）
export_windows_symbols()  # 导出Windows符号（Windows平台相关）

# 查找依赖包
set(THIS_PACKAGE_INCLUDE_DEPENDS
  hardware_interface  # 硬件接口包，用于硬件抽象
  pluginlib          # 插件库，用于动态加载插件
  rclcpp             # ROS2 C++客户端库
  rclcpp_lifecycle   # ROS2生命周期管理库
)

# 指定所需的ros2_control版本
find_package(controller_manager 4.0.0)
# 处理找不到所需版本的情况
if(NOT controller_manager_FOUND)
  message(FATAL_ERROR "ros2_control版本4.0.0或更高版本是必需的。 "
  "您是否使用了正确的ros2_control_demos仓库分支？")
endif()

# 查找依赖包
find_package(backward_ros REQUIRED)  # 用于堆栈回溯和调试信息
find_package(ament_cmake REQUIRED)   # ROS2构建系统
foreach(Dependency IN ITEMS ${THIS_PACKAGE_INCLUDE_DEPENDS})
  find_package(${Dependency} REQUIRED)  # 循环查找所有依赖包
endforeach()

## 编译配置
# 创建共享库（硬件插件）
add_library(
  ros2_control_demo_example_1
  SHARED  # 生成共享库（.so文件）
  hardware/rrbot.cpp  # 硬件实现源文件
)
target_compile_features(ros2_control_demo_example_1 PUBLIC cxx_std_17)  # 使用C++17标准
target_include_directories(ros2_control_demo_example_1 PUBLIC
$<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/hardware/include>  # 构建时包含路径
$<INSTALL_INTERFACE:include/ros2_control_demo_example_1>  # 安装后包含路径
)
target_link_libraries(ros2_control_demo_example_1 PUBLIC
  hardware_interface::hardware_interface  # 链接硬件接口库
  pluginlib::pluginlib                    # 链接插件库
  rclcpp::rclcpp                          # 链接ROS2 C++库
  rclcpp_lifecycle::rclcpp_lifecycle      # 链接生命周期管理库
)

# 导出硬件插件描述文件
pluginlib_export_plugin_description_file(hardware_interface ros2_control_demo_example_1.xml)

# 安装配置
# 安装头文件到include目录
install(
  DIRECTORY hardware/include/
  DESTINATION include/ros2_control_demo_example_1
)
# 安装描述文件（launch、ros2_control、urdf）到share目录
install(
  DIRECTORY description/launch description/ros2_control description/urdf
  DESTINATION share/ros2_control_demo_example_1
)
# 安装启动文件和配置文件到share目录
install(
  DIRECTORY bringup/launch bringup/config
  DESTINATION share/ros2_control_demo_example_1
)
# 安装编译好的库文件
install(TARGETS ros2_control_demo_example_1
  EXPORT export_ros2_control_demo_example_1
  ARCHIVE DESTINATION lib     # 静态库安装路径
  LIBRARY DESTINATION lib     # 共享库安装路径
  RUNTIME DESTINATION bin     # 可执行文件安装路径
)

if(BUILD_TESTING)  # 如果启用测试
  find_package(ament_cmake_pytest REQUIRED)  # 查找pytest测试框架

  # 添加各种测试用例
  ament_add_pytest_test(example_1_urdf_xacro test/test_urdf_xacro.py)  # URDF/xacro文件测试
  ament_add_pytest_test(view_example_1_launch test/test_view_robot_launch.py)  # 查看机器人启动测试
  ament_add_pytest_test(run_example_1_launch test/test_rrbot_launch.py)  # RRBot启动测试
  ament_add_pytest_test(run_example_1_launch_cli_direct test/test_rrbot_launch_cli_direct.py)  # 直接CLI启动测试
endif()


## 导出配置
ament_export_targets(export_ros2_control_demo_example_1 HAS_LIBRARY_TARGET)  # 导出目标
ament_export_dependencies(${THIS_PACKAGE_INCLUDE_DEPENDS})  # 导出依赖关系
ament_package()  # 完成ament包配置
