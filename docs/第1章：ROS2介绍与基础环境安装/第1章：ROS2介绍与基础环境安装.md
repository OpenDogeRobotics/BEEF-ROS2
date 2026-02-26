# 第一章：ROS2介绍与基础环境安装

## 1. ROS2是什么？

### 一句话概括
ROS2是构建机器人应用的开源框架。

### 核心特点
- **消息分发管道系统**：提供分布式开发框架（机器人领域的Spring）
- **功能包生态**：大量现成的功能包（Packages），涵盖导航、感知、控制等常见任务
- **开发效率**：可直接复用现有功能包而非从零编写代码

### 工具链优势
- **跨平台支持**：多种编程语言（C++、Python等）和操作系统（Linux为主）
- **配套工具**：
  - 仿真工具：Gazebo
  - 可视化工具：RViz
  - 调试工具：rqt等

## 2. 安装ROS2系统需求

### 操作系统选择

#### Windows系统（不推荐）
- **支持版本**：ROS2官方支持Windows 10/11
- **缺点**：
  - 需手动配置VS2019/2022编译环境
  - 依赖管理复杂
  - 调试困难
- **适用场景**：仅建议熟悉CMake/Visual Studio的高级用户

#### Linux系统（强烈推荐）
- **首选发行版**：Ubuntu（官方主要支持平台）
- **优势**：
  - 开箱即用的ROS2支持
  - 完善的开发工具链（colcon、rviz2等）
- **版本对应关系**：
  - ROS2 Humble → Ubuntu 22.04
  - ROS2 Foxy → Ubuntu 20.04

### 开发环境方案
1. **Windows原生开发（不推荐）**
   - 开发流程较为复杂
   - 前10章教程不考虑此方案

2. **Linux原生开发（推荐）**
   - 目前绝大多数ROS系统运行于Linux上

3. **Linux虚拟机开发（推荐新手）**
   - **推荐组合**：VMware + Ubuntu
   - **不推荐VirtualBox原因**：
     - 使用不如VMware简便
     - 稳定性、易用性较差

## 3. ROS2安装方法

### 推荐方式：一键安装脚本
```shell
wget http://fishros.com/install -O fishros && . fishros
```
- 可自由选择安装版本

### 手动安装方式
参考大鱼大ROS教程：
[Ubuntu安装ROS2教程](https://www.yuque.com/dashi-93rfh/gg7zab/oulnu2l23gra52g3?singleDoc# 《3、Ubuntu安装ROS2》)

## 4. 为什么选择ROS2而非ROS1？

### ROS1的技术瓶颈
1. **通信架构局限**：
   - 依赖中心化的Master节点
   - 实时性差（工业机械臂控制场景明显）
   - 缺乏标准化的QoS策略

2. **跨平台与扩展性不足**
3. **维护成本高**：社区资源已向ROS2转移

### ROS2的优势升级
1. **多平台支持**：
   - Linux/Windows/macOS/RTOS
   - 嵌入式系统兼容
2. **编译系统改进**：
   - 支持跨语言（C++/Python/Java等）并行构建
3. **安全性增强**：
   - 内置TLS加密
   - DDS安全协议

### 总结
**ROS2是真正的工业级机器人开发框架，ROS1只是玩具！**
