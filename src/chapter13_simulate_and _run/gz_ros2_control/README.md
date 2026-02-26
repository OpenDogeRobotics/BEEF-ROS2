# gz_ros2_control

许可证 | 构建状态 | 包构建
:---------: | :----: | :----------:
[![License](https://img.shields.io/badge/License-Apache%202.0-blue.svg)](https://opensource.org/licenses/Apache-2.0) |  [![Build Status](https://build.ros2.org/buildStatus/icon?job=Rdev__gz_ros2_control__ubuntu_noble_amd64)](https://build.ros2.org/job/Rdev__gz_ros2_control__ubuntu_noble_amd64/) |  [![Build Status](https://build.ros2.org/buildStatus/icon?job=Rbin_uN64__gz_ros2_control__ubuntu_noble_amd64__binary)](https://build.ros2.org/job/Rbin_uN64__gz_ros2_control__ubuntu_noble_amd64__binary/)

这是一个用于将 `ros2_control` 控制器架构与 [Gazebo](http://gazebosim.org/) 仿真器集成的 ROS 2 包。
关于 `ros2_control` 的更多信息可以在[这里](https://control.ros.org/)找到。

该包提供了一个 Gazebo-Sim 系统插件，它实例化一个 `ros2_control` 控制器管理器并将其连接到 Gazebo 模型。

## 兼容性矩阵

ROS 版本 | Gazebo 版本 | 分支 | 二进制文件托管位置 | APT 密钥
-- | -- | -- | -- | --
Rolling | Ionic | [rolling](https://github.com/ros-controls/gz_ros2_control/tree/rolling) | [packages.ros.org](https://packages.ros.org) | `ros-rolling-gz-ros2-control`
Kilted | Ionic | [kilted](https://github.com/ros-controls/gz_ros2_control/tree/kilted) | [packages.ros.org](https://packages.ros.org) | `ros-kilted-gz-ros2-control`
Jazzy | Harmonic | [jazzy](https://github.com/ros-controls/gz_ros2_control/tree/jazzy) | [packages.ros.org](https://packages.ros.org) | `ros-jazzy-gz-ros2-control`
Humble | Fortress | [humble](https://github.com/ros-controls/gz_ros2_control/tree/humble) | [packages.ros.org](https://packages.ros.org) | `ros-humble-gz-ros2-control`
Humble | Harmonic | [humble](https://github.com/ros-controls/gz_ros2_control/tree/humble) | 从源码构建 | -

## 文档

请参阅[文档文件](doc/index.rst)或[control.ros.org](https://control.ros.org/rolling/doc/gz_ros2_control/doc/index.html)

## 贡献

作为一个开源项目，我们欢迎每一位贡献者，无论他们的背景和经验如何。选择一个[PR](https://github.com/ros-controls/gz_ros2_control/pulls)并审查它，或者[创建你自己的](https://github.com/ros-controls/gz_ros2_control/contribute)！
如果你是项目的新手，请阅读[贡献指南](https://control.ros.org/rolling/doc/contributing/contributing.html)以获取更多关于如何开始的信息。我们很乐意帮助你完成第一次贡献。

## 构建状态

ROS 2 发行版 | 分支 | 构建状态 | 文档
:----------: | :----: | :----------: | :-----------:
**Rolling** | [`rolling`](https://github.com/ros-controls/gz_ros2_control/tree/rolling) | [![gazebo_ros2_control CI - Rolling](https://github.com/ros-controls/gz_ros2_control/actions/workflows/ci-rolling.yaml/badge.svg?branch=rolling)](https://github.com/ros-controls/gz_ros2_control/actions/workflows/ci-rolling.yaml) | [文档](https://control.ros.org/rolling/index.html) <br> [API 参考](https://control.ros.org/rolling/doc/api/index.html)
**Kilted** | [`kilted`](https://github.com/ros-controls/gz_ros2_control/tree/kilted) | [![gazebo_ros2_control CI - Kilted](https://github.com/ros-controls/gz_ros2_control/actions/workflows/ci-kilted.yaml/badge.svg?branch=rolling)](https://github.com/ros-controls/gz_ros2_control/actions/workflows/ci-kilted.yaml) | [文档](https://control.ros.org/kilted/index.html) <br> [API 参考](https://control.ros.org/kilted/doc/api/index.html)
**Jazzy** | [`jazzy`](https://github.com/ros-controls/gz_ros2_control/tree/jazzy) | [![gazebo_ros2_control CI - Jazzy](https://github.com/ros-controls/gz_ros2_control/actions/workflows/ci-jazzy.yaml/badge.svg?branch=rolling)](https://github.com/ros-controls/gz_ros2_control/actions/workflows/ci-jazzy.yaml) | [文档](https://control.ros.org/jazzy/index.html) <br> [API 参考](https://control.ros.org/jazzy/doc/api/index.html)
**Humble** | [`humble`](https://github.com/ros-controls/gz_ros2_control/tree/humble) | [![ign_ros2_control CI - Humble](https://github.com/ros-controls/gz_ros2_control/actions/workflows/ci-humble.yaml/badge.svg?branch=humble)](https://github.com/ros-controls/gz_ros2_control/actions/workflows/ci-humble.yaml) | [文档](https://control.ros.org/humble/index.html) <br> [API 参考](https://control.ros.org/humble/doc/api/index.html)

## 致谢

该项目已收到来自[control.ros.org 上列出的](https://control.ros.org/rolling/doc/acknowledgements/acknowledgements.html)公司和机构的重大贡献
