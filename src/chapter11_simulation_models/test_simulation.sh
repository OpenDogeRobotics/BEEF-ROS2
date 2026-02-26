#!/bin/bash

echo "=== Gazebo机器人仿真测试脚本 ==="
echo ""

# 检查ROS2环境
echo "1. 检查ROS2环境..."
if command -v ros2 &> /dev/null; then
    echo "   ✓ ROS2已安装"
    echo "   ROS2版本信息已加载"
else
    echo "   ✗ ROS2未安装"
    exit 1
fi

# 检查Gazebo
echo ""
echo "2. 检查Gazebo..."
if command -v gz &> /dev/null; then
    echo "   ✓ Gazebo已安装"
    gz --version
elif command -v gazebo &> /dev/null; then
    echo "   ✓ Gazebo Classic已安装"
    gazebo --version
else
    echo "   ✗ Gazebo未安装"
    echo "   请运行: sudo apt install gz-garden"
    exit 1
fi

# 检查包是否安装
echo ""
echo "3. 检查包安装..."
if ros2 pkg list | grep -q gazebo_robot_sim; then
    echo "   ✓ gazebo_robot_sim包已安装"
else
    echo "   ✗ gazebo_robot_sim包未安装"
    echo "   请运行: colcon build --packages-select gazebo_robot_sim"
    exit 1
fi

# 检查launch文件
echo ""
echo "4. 检查launch文件..."
if ros2 launch gazebo_robot_sim gazebo_launch.py --print &> /dev/null; then
    echo "   ✓ launch文件正常"
else
    echo "   ✗ launch文件有问题"
    exit 1
fi

# 检查话题列表
echo ""
echo "5. 检查可用话题..."
echo "   启动仿真后，您应该能看到以下话题："
echo "   - /scan (激光雷达数据)"
echo "   - /diff_drive_controller/odom (里程计)"
echo "   - /diff_drive_controller/cmd_vel_unstamped (速度命令)"
echo "   - /robot_description (机器人描述)"

echo ""
echo "=== 测试完成 ==="
echo ""
echo "要启动仿真，请运行："
echo "ros2 launch gazebo_robot_sim gazebo_launch.py"
echo ""
echo "要查看话题，请运行："
echo "ros2 topic list"
echo ""
echo "要手动控制机器人，请运行："
echo "ros2 run teleop_twist_keyboard teleop_twist_keyboard" 