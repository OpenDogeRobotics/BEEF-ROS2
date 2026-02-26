import { defineConfig } from 'vitepress'

// https://vitepress.dev/reference/site-config
export default defineConfig({
  title: "BEEF-ROS",
  description: "BEEF-ROS by Undefine Innovation",
  themeConfig: {
    nav: [
      { text: '首页', link: '/' },
      {
        text: 'C++版本',
        items: [
          { text: '第1章：ROS2介绍与基础环境安装', link: '/第1章：ROS2介绍与基础环境安装/第1章：ROS2介绍与基础环境安装' },
          { text: '第2章：ROS2核心概念与Turtlesim示例', link: '/第2章：ROS2核心概念与Turtlesim示例/第2章：ROS2核心概念与Turtlesim示例' },
          { text: '第3章：第一个ROS2示例', link: '/第3章：第一个ROS2示例/第3章：第一个ROS2示例（C++版）' },
          { text: '第4章：接口开发实战', link: '/第4章：接口开发实战/第4章：接口开发实战' },
          { text: '第5章：Launch文件与项目管理', link: '/第5章：Launch文件与项目管理/第5章：Launch文件与项目管理（C++版）' },
          { text: '第6章：TF2与多坐标系实战', link: '/第6章：TF2与多坐标系实战/第6.1章：TF2基础与小海龟演示' },
          { text: '第7章：URDF与机器人模型', link: '/第7章：URDF与机器人模型/第7章：URDF与机器人模型' },
          { text: '第8章：DDS与ROS2', link: '/第8章：DDS与ROS2/第8章：DDS与ROS2' },
          { text: '第9章：ROS2测试与调试', link: '/第9章：ROS2测试与调试/第9章：ROS2测试与调试（C++版）' },
          { text: '第10章：rviz教程', link: '/第10章：rviz教程/第10章：rviz教程' },
          { text: '第11章：rosbag2教程', link: '/第11章：rosbag2教程/第12章：rosbag2教程' },
          { text: '第12章：仿真与机器人模拟', link: '/第12章：仿真与机器人模拟/在虚拟世界中征服ROS——Gazebo仿真与ros2_control实战入门（上）' },
        ]
      },
      {
        text: 'Python版本',
        items: [
          { text: '第1章：ROS2介绍与基础环境安装', link: '/第1章：ROS2介绍与基础环境安装/第1章：ROS2介绍与基础环境安装' },
          { text: '第2章：ROS2核心概念与Turtlesim示例', link: '/第2章：ROS2核心概念与Turtlesim示例/第2章：ROS2核心概念与Turtlesim示例' },
          { text: '第3章：第一个ROS2示例', link: '/第3章：第一个ROS2示例/第3章：第一个ROS2示例（python版)' },
          { text: '第4章：接口开发实战', link: '/第4章：接口开发实战/第4章：接口开发实战（Python版）' },
          { text: '第5章：Launch文件与项目管理', link: '/第5章：Launch文件与项目管理/第5章：Launch文件与项目管理（Python版）' },
          { text: '第6章：TF2与多坐标系实战', link: '/第6章：TF2与多坐标系实战/第6.1章：TF2基础与小海龟演示' },
          { text: '第7章：URDF与机器人模型', link: '/第7章：URDF与机器人模型/第7章：URDF与机器人模型' },
          { text: '第8章：DDS与ROS2', link: '/第8章：DDS与ROS2/第8章：DDS与ROS2' },
          { text: '第9章：ROS2测试与调试', link: '/第9章：ROS2测试与调试/第9章：ROS2测试与调试（Python版）' },
          { text: '第10章：rviz教程', link: '/第10章：rviz教程/第10章：rviz教程' },
          { text: '第11章：rosbag2教程', link: '/第11章：rosbag2教程/第12章：rosbag2教程' },
          { text: '第12章：仿真与机器人模拟', link: '/第12章：仿真与机器人模拟/在虚拟世界中征服ROS——Gazebo仿真与ros2_control实战入门（上）' },
        ]
      },
      {
        text: '番外',
        items: [
          { text: '番外1：ROS1到ROS2迁移', link: '/番外1：ROS1到ROS2迁移/番外1：ROS1到ROS2迁移' },
          { text: '番外2：借助大型开源项目理解ROS2', link: '/番外2：借助大型开源项目理解ROS2/番外2：借助大型开源项目理解ROS2' },
          { text: '番外3：安全', link: '/番外3：安全/番外3：安全' },
        ]
      },
      {
        text: '最终章',
        items: [
          { text: '最终章：课程总结与拓展', link: '/最终章（复习与总集）：一篇教程彻底入门ROS2！/最终章：课程总结与拓展' },
        ]
      }
    ],
    sidebar: [
      {
        text: 'C++版本',
        items: [
          { text: '第1章：ROS2介绍与基础环境安装', link: '/第1章：ROS2介绍与基础环境安装/第1章：ROS2介绍与基础环境安装' },
          { text: '第2章：ROS2核心概念与Turtlesim示例', link: '/第2章：ROS2核心概念与Turtlesim示例/第2章：ROS2核心概念与Turtlesim示例' },
          { text: '第3章：第一个ROS2示例', link: '/第3章：第一个ROS2示例/第3章：第一个ROS2示例（C++版）' },
          { text: '第4章：接口开发实战', link: '/第4章：接口开发实战/第4章：接口开发实战' },
          { text: '第5章：Launch文件与项目管理', link: '/第5章：Launch文件与项目管理/第5章：Launch文件与项目管理（C++版）' },
          { text: '第6.1章：TF2基础与小海龟演示', link: '/第6章：TF2与多坐标系实战/第6.1章：TF2基础与小海龟演示' },
          { text: '第6.2章：TF2进阶开发与调试实战', link: '/第6章：TF2与多坐标系实战/第6.2章：TF2进阶开发与调试实战' },
          { text: '第6.3章：四元数基础与实用技巧', link: '/第6章：TF2与多坐标系实战/第6.3章：四元数基础与实用技巧' },
          { text: '第6.4章：MessageFilter与传感器数据处理', link: '/第6章：TF2与多坐标系实战/第6.4章：MessageFilter与传感器数据处理' },
          { text: '第6.5章：TF2调试技巧与故障排除', link: '/第6章：TF2与多坐标系实战/第6.5章：TF2调试技巧与故障排除' },
          { text: '第6章例程特殊说明：TF2演示包说明', link: '/第6章：TF2与多坐标系实战/第6章例程特殊说明：TF2演示包说明' },
          { text: '第7章：URDF与机器人模型', link: '/第7章：URDF与机器人模型/第7章：URDF与机器人模型' },
          { text: '第8章：DDS与ROS2', link: '/第8章：DDS与ROS2/第8章：DDS与ROS2' },
          { text: '第9章：ROS2测试与调试', link: '/第9章：ROS2测试与调试/第9章：ROS2测试与调试（C++版）' },
          { text: '第10章：rviz教程', link: '/第10章：rviz教程/第10章：rviz教程' },
          { text: '第11章：rosbag2教程', link: '/第11章：rosbag2教程/第12章：rosbag2教程' },
          { text: '第12章：仿真与机器人模拟（上）', link: '/第12章：仿真与机器人模拟/在虚拟世界中征服ROS——Gazebo仿真与ros2_control实战入门（上）' },
          { text: '第12章：仿真与机器人模拟（下）', link: '/第12章：仿真与机器人模拟/在虚拟世界中征服ROS——Gazebo仿真与ros2_control实战入门（下）' },
        ]
      },
      {
        text: 'Python版本',
        items: [
          { text: '第1章：ROS2介绍与基础环境安装', link: '/第1章：ROS2介绍与基础环境安装/第1章：ROS2介绍与基础环境安装' },
          { text: '第2章：ROS2核心概念与Turtlesim示例', link: '/第2章：ROS2核心概念与Turtlesim示例/第2章：ROS2核心概念与Turtlesim示例' },
          { text: '第3章：第一个ROS2示例', link: '/第3章：第一个ROS2示例/第3章：第一个ROS2示例（python版)' },
          { text: '第4章：接口开发实战', link: '/第4章：接口开发实战/第4章：接口开发实战（Python版）' },
          { text: '第5章：Launch文件与项目管理', link: '/第5章：Launch文件与项目管理/第5章：Launch文件与项目管理（Python版）' },
          { text: '第6.1章：TF2基础与小海龟演示', link: '/第6章：TF2与多坐标系实战/第6.1章：TF2基础与小海龟演示' },
          { text: '第6.2章：TF2进阶开发与调试实战', link: '/第6章：TF2与多坐标系实战/第6.2章：TF2进阶开发与调试实战（Python版）' },
          { text: '第6.3章：四元数基础与实用技巧', link: '/第6章：TF2与多坐标系实战/第6.3章：四元数基础与实用技巧' },
          { text: '第6.4章：MessageFilter与传感器数据处理', link: '/第6章：TF2与多坐标系实战/第6.4章：MessageFilter与传感器数据处理' },
          { text: '第6.5章：TF2调试技巧与故障排除', link: '/第6章：TF2与多坐标系实战/第6.5章：TF2调试技巧与故障排除' },
          { text: '第6章例程特殊说明：TF2演示包说明', link: '/第6章：TF2与多坐标系实战/第6章例程特殊说明：TF2演示包说明' },
          { text: '第7章：URDF与机器人模型', link: '/第7章：URDF与机器人模型/第7章：URDF与机器人模型' },
          { text: '第8章：DDS与ROS2', link: '/第8章：DDS与ROS2/第8章：DDS与ROS2' },
          { text: '第9章：ROS2测试与调试', link: '/第9章：ROS2测试与调试/第9章：ROS2测试与调试（Python版）' },
          { text: '第10章：rviz教程', link: '/第10章：rviz教程/第10章：rviz教程' },
          { text: '第11章：rosbag2教程', link: '/第11章：rosbag2教程/第12章：rosbag2教程' },
          { text: '第12章：仿真与机器人模拟（上）', link: '/第12章：仿真与机器人模拟/在虚拟世界中征服ROS——Gazebo仿真与ros2_control实战入门（上）' },
          { text: '第12章：仿真与机器人模拟（下）', link: '/第12章：仿真与机器人模拟/在虚拟世界中征服ROS——Gazebo仿真与ros2_control实战入门（下）' },
        ]
      },
      {
        text: '部分教程的详细版',
        items: [
          { text: '第9章：ROS2测试与调试(高级版C++)', link: '/第9章：ROS2测试与调试/第9章：ROS2测试与调试(高级版C++) ' },
          { text: '第9章：ROS2测试与调试(高级版Python)', link: '/第9章：ROS2测试与调试/第9章：ROS2测试与调试(高级版Python)' },
          { text: '第8.0章：DDS与ROS2（高级版）', link: '/第8章：DDS与ROS2/第8.0章：DDS与ROS2（高级版）' },
          { text: '第11章：从bag文件读取数据(C++)', link: '/第11章：rosbag2教程/rosbag的读取和录制(C++)' },
          { text: '第11章：从bag文件读取数据(Python)', link: '/第11章：rosbag2教程/rosbag的读取和录制(python)' },
        ]
      },
      {
        text: '番外',
        items: [
          { text: '番外1：ROS1到ROS2迁移', link: '/番外1：ROS1到ROS2迁移/番外1：ROS1到ROS2迁移' },
          { text: '番外2：借助大型开源项目理解ROS2', link: '/番外2：借助大型开源项目理解ROS2/番外2：借助大型开源项目理解ROS2' },
          { text: '番外3：安全', link: '/番外3：安全/番外3：安全' },
        ]
      },
      {
        text: '最终章',
        items: [
          { text: '最终章：课程总结与拓展', link: '/最终章（复习与总集）：一篇教程彻底入门ROS2！/最终章：课程总结与拓展' },
        ]
      }
    ],
    socialLinks: [
      { icon: 'github', link: 'https://github.com/vuejs/vitepress' }
    ]
  }
})
