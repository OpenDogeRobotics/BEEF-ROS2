# 第9章：ROS2测试与调试例程（C++ & Python）

## 目录结构 Structure

```
chapter09_testing_debugging/
├── cpp/                # C++ 例程
│   ├── CMakeLists.txt
│   ├── package.xml
│   ├── src/
│   │   └── debug_demo.cpp
│   ├── test/
│   │   └── tutorial_test.cpp
│   └── launch/
│       └── debug_demo_launch.py
├── python/             # Python 例程
│   ├── CMakeLists.txt
│   ├── package.xml
│   ├── src/
│   │   └── debug_demo.py
│   ├── tests/
│   │   └── test_math.py
│   └── launch/
│       └── debug_demo_launch.py
```

## 功能简介 Introduction

- **C++/Python主程序**：定时输出日志，便于调试和日志功能演示。
- **单元测试**：
  - C++ 使用 GTest，示例断言 2+2=4。
  - Python 使用 pytest，示例断言 2+2=4。
- **Launch文件**：一键启动调试节点。

## 编译与测试 Build & Test

### 1. 编译 Compile

```bash
colcon build --packages-select chapter09_testing_debugging_cpp chapter09_testing_debugging_python
```

### 2. 运行测试 Run Tests

```bash
colcon test --packages-select chapter09_testing_debugging_cpp chapter09_testing_debugging_python
```

### 3. 启动节点 Launch Node

- C++:
  ```bash
  ros2 launch chapter09_testing_debugging_cpp debug_demo_launch.py
  ```
- Python:
  ```bash
  ros2 launch chapter09_testing_debugging_python debug_demo_launch.py
  ```

## 说明说明
- 例程仅为测试与调试功能演示，便于学习ROS2包的测试、日志与launch用法。
- 如需添加更复杂的测试或调试功能，请参考本章源码并结合实际需求扩展。

---

# Chapter 9: ROS2 Testing & Debugging Demos (C++ & Python)

## Structure

See above for directory tree.

## Features
- **C++/Python main node**: Periodically logs info for debugging demonstration.
- **Unit tests**:
  - C++: GTest, simple assert 2+2=4.
  - Python: pytest, simple assert 2+2=4.
- **Launch files**: One-click launch for debug node.

## Build & Test
See above for commands.

## Note
- These demos are for learning/testing ROS2 test, logging, and launch basics.
- For more advanced features, extend based on this template. 