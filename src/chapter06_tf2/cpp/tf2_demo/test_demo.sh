#!/bin/bash

echo "=== TF2演示测试脚本 ==="
echo ""

# 检查ROS2环境
if ! command -v ros2 &> /dev/null; then
    echo "错误: ROS2未安装或环境未配置"
    exit 1
fi

echo "1. 检查tf2_demo包是否可用..."
if ! ros2 pkg list | grep -q tf2_demo; then
    echo "错误: tf2_demo包未找到，请先编译"
    exit 1
fi

echo "✓ tf2_demo包已找到"

echo ""
echo "2. 检查launch文件..."
if [ ! -f "$(ros2 pkg prefix tf2_demo)/share/tf2_demo/launch/tf2_demo.launch.py" ]; then
    echo "错误: launch文件未找到"
    exit 1
fi

echo "✓ launch文件已找到"

echo ""
echo "3. 检查可执行文件..."
executables=("static_tf2_broadcaster" "dynamic_tf2_broadcaster" "fixed_frame_broadcaster" "tf2_listener")
for exec in "${executables[@]}"; do
    if [ ! -f "$(ros2 pkg prefix tf2_demo)/lib/tf2_demo/$exec" ]; then
        echo "错误: $exec 可执行文件未找到"
        exit 1
    fi
    echo "✓ $exec 可用"
done

echo ""
echo "=== 所有检查通过！ ==="
echo ""
echo "运行演示的命令："
echo "1. 启动演示: ros2 launch tf2_demo tf2_demo.launch.py"
echo "2. 控制海龟: ros2 run turtlesim turtle_teleop_key"
echo ""
echo "调试命令："
echo "- 查看坐标系: ros2 run tf2_tools view_frames"
echo "- 查看变换: ros2 run tf2_ros tf2_echo turtle1 turtle2"
echo "- 查看静态变换: ros2 topic echo /tf_static"
echo ""
echo "演示将显示："
echo "- turtlesim窗口（两只海龟）"
echo "- RViz窗口（坐标系可视化）"
echo "- turtle2自动跟随turtle1" 