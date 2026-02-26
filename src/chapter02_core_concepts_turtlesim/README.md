# 小海龟Demo一键启动脚本说明

本目录包含用于一键启动ROS2小海龟演示环境的脚本：`turtlesim_demo.sh`

## 功能简介
- 自动检测并安装`turtlesim`和`rqt`工具
- 分别在新终端窗口启动：
  1. 小海龟仿真节点
  2. 键盘控制节点
  3. 工具命令终端（可用于输入ros2相关命令）
- 便于体验第二章所有实操内容

## 使用方法

1. 打开终端，进入本目录：
   ```bash
   cd src/chapter02_core_concepts_turtlesim
   ```
2. 赋予脚本可执行权限（如未赋权）：
   ```bash
   chmod +x turtlesim_demo.sh
   ```
3. 运行脚本：
   ```bash
   ./turtlesim_demo.sh
   ```

脚本会自动为你打开3个新终端窗口，分别运行小海龟仿真、键盘控制和命令操作。

> 需要桌面环境支持（如Ubuntu桌面版），并已安装`gnome-terminal`。

更多细节请参考《第2章：ROS2核心概念与Turtlesim示例》课程内容。 