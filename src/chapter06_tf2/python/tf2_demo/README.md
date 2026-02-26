# TF2演示包（Python版）

## 目录结构 Structure
```
tf2_demo_python/
├── CMakeLists.txt
├── package.xml
├── src/
│   ├── static_tf2_broadcaster.py
│   ├── dynamic_tf2_broadcaster.py
│   ├── fixed_frame_broadcaster.py
│   └── tf2_listener.py
├── launch/
│   └── tf2_demo.launch.py
├── tests/
│   └── test_math.py
```

## 功能简介 Introduction
- 静态、动态、固定帧TF2广播器与监听器的Python实现。
- 支持turtlesim演示与RViz可视化。
- 提供pytest单元测试示例。

## 编译与运行 Build & Run

### 1. 编译 Compile
```bash
colcon build --packages-select tf2_demo_python
```

### 2. 运行演示 Launch Demo
```bash
ros2 launch tf2_demo_python tf2_demo.launch.py
```

### 3. 运行测试 Run Tests
```bash
colcon test --packages-select tf2_demo_python
```

## 说明 Note
- 需先安装turtlesim、rviz2等依赖。
- 例程仅为TF2功能演示，便于学习和扩展。

---

# TF2 Demo Package (Python)

## Structure
See above for directory tree.

## Features
- Python implementation of static, dynamic, fixed frame TF2 broadcasters and listener.
- Supports turtlesim demo and RViz visualization.
- Includes pytest unit test example.

## Build & Run
See above for commands.

## Note
- Make sure turtlesim, rviz2, etc. are installed.
- This demo is for learning and extension. 