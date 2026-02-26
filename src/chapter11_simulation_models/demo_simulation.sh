#!/bin/bash

echo "=== Gazebo机器人仿真演示 ==="
echo ""

# 设置环境变量
echo "1. 设置环境变量..."
source /opt/ros/humble/setup.bash
source ~/Desktop/BEEF-ROS/install/setup.bash
export GAZEBO_MODEL_PATH=$GAZEBO_MODEL_PATH:~/Desktop/BEEF-ROS/src/chapter11_simulation_models/models
echo "   ✓ 环境变量已设置"

echo ""
echo "2. 启动仿真环境..."
echo "   正在启动Gazebo仿真，请稍等..."
echo "   这将打开Gazebo GUI和RViz可视化界面"
echo ""

# 启动仿真
ros2 launch gazebo_robot_sim gazebo_launch.py &

# 等待仿真启动
sleep 10

echo ""
echo "3. 仿真已启动！"
echo "   您现在应该能看到："
echo "   - Gazebo窗口中的机器人和障碍物"
echo "   - RViz窗口中的机器人模型和传感器数据"
echo ""

echo "4. 可用的控制选项："
echo "   a) 自动避障模式（默认启用）"
echo "   b) 手动控制模式"
echo ""

echo "5. 要手动控制机器人，请在新终端中运行："
echo "   ros2 run teleop_twist_keyboard teleop_twist_keyboard"
echo ""

echo "6. 要查看话题数据，请运行："
echo "   ros2 topic list"
echo "   ros2 topic echo /scan"
echo "   ros2 topic echo /diff_drive_controller/odom"
echo ""

echo "7. 要停止仿真，请按 Ctrl+C"
echo ""

echo "=== 演示说明 ==="
echo "- 机器人会自动避开红色、绿色、蓝色障碍物"
echo "- 激光雷达数据会显示在RViz中"
echo "- 里程计信息会实时更新"
echo "- 您可以使用键盘手动控制机器人"
echo ""

# 等待用户输入
read -p "按回车键继续，或按Ctrl+C退出..."

echo ""
echo "仿真正在运行中..."
echo "请查看Gazebo和RViz窗口来观察机器人行为" 