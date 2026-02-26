#!/bin/bash
# 一键启动小海龟demo环境
# 参考：第2章：ROS2核心概念与Turtlesim示例

# 检查是否已安装turtlesim
if ! dpkg -l | grep -q ros-humble-turtlesim; then
  echo "未检测到turtlesim，正在安装..."
  sudo apt update
  sudo apt install -y ros-humble-turtlesim
fi

# 检查是否已安装rqt
if ! dpkg -l | grep -q ros-humble-rqt; then
  echo "未检测到rqt，正在安装..."
  sudo apt install -y '~nros-humble-rqt*'
fi

# 启动小海龟仿真节点
gnome-terminal -- bash -c "source /opt/ros/humble/setup.bash; ros2 run turtlesim turtlesim_node; exec bash" &

# 启动键盘控制节点
sleep 2
gnome-terminal -- bash -c "source /opt/ros/humble/setup.bash; ros2 run turtlesim turtle_teleop_key; exec bash" &

# 启动工具命令终端
sleep 2
gnome-terminal -- bash -c "source /opt/ros/humble/setup.bash; echo '已为你准备好工具命令终端，可输入ros2相关命令'; exec bash" &

# 可选：启动rqt
# sleep 2
# gnome-terminal -- bash -c "source /opt/ros/humble/setup.bash; rqt; exec bash" &

echo "小海龟demo环境已全部启动！" 