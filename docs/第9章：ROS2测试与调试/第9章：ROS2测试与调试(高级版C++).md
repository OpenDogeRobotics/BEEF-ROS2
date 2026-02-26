# ROS 2 测试、跟踪、日志与监控全解析（C++版）

## 一、基础测试入门

### 1. 构建并运行您的测试

ROS 2 推荐使用 `colcon` 工具来编译和运行测试，它能统一管理不同类型的包和测试框架。

- **基本命令**：在工作空间根目录下执行以下命令，即可运行所有包的测试
  ```bash
  colcon test --ctest-args tests [package_selection_args]
  ```
  其中 `[package_selection_args]` 是可选参数，用于指定只测试某些包。

- **指定测试包**：如果只想测试某个特定的包，可以使用 `--packages-select` 参数
  ```bash
  colcon test --packages-select my_package
  ```

> **重要提示**：在运行测试前，无需手动 `source` 工作空间。`colcon test` 会自动确保测试在正确的环境下运行，并能访问所有依赖项，这大大简化了测试流程。

### 2. 检查测试结果

测试完成后，需要查看测试结果以了解测试是否通过，以及失败的原因。

- **查看所有测试结果**：使用以下命令可以查看所有测试的总体结果
  ```bash
  colcon test-result --all
  ```

- **查看失败详情**：如果有测试失败，想要查看具体的失败信息，可以加上 `--verbose` 标志
  ```bash
  colcon test-result --all --verbose
  ```
  该命令会显示失败的测试用例名称、失败原因等详细信息，帮助定位问题。

### 3. 使用 GDB 调试测试

当测试出现崩溃或异常行为时，GDB（GNU 调试器）是一个强大的工具，可以帮助我们定位问题所在。

ROS 2 官方提供了详细的 GDB 调试教程，您可以参考 [GDB 调试教程](https://docs.ros.org/en/rolling/Tutorials/Advanced/Using-GDB.html) 来学习如何结合 GDB 调试 ROS 2 测试。

### 4. 使用 GTest 用 C++ 编写基本测试

Google Test（GTest）是一个流行的 C++ 测试框架，在 ROS 2 中可以很方便地使用它来编写测试。假设您已经有一个基本的 `ament_cmake` 包，下面是添加测试的步骤：

#### 步骤 1：新建测试源文件
在包内创建 `test` 目录，并在该目录下新建 `tutorial_test.cpp` 文件，内容如下：
```cpp
#include <gtest/gtest.h>

// 定义测试用例，第一个参数是测试组名称，第二个是测试用例名称
TEST(package_name, a_first_test)
{
  // 断言 2 + 2 等于 4，如果不成立则测试失败
  ASSERT_EQ(4, 2 + 2);
}

int main(int argc, char ** argv)
{
  // 初始化 Google Test
  testing::InitGoogleTest(&argc, argv);
  // 运行所有测试
  return RUN_ALL_TESTS();
}
```

#### 步骤 2：修改 package.xml
测试需要依赖 `ament_cmake_gtest` 包，因此需要在 `package.xml` 中添加测试依赖：
```xml
<test_depend>ament_cmake_gtest</test_depend>
```

#### 步骤 3：修改 CMakeLists.txt
在 `CMakeLists.txt` 中的 `if(BUILD_TESTING)` 块中添加测试相关配置：
```cmake
if(BUILD_TESTING)
  # 查找 ament_cmake_gtest 包
  find_package(ament_cmake_gtest REQUIRED)
  # 添加测试目标，第一个参数是测试目标名称，第二个是测试源文件
  ament_add_gtest(${PROJECT_NAME}_tutorial_test test/tutorial_test.cpp)
  # 设置测试目标的包含目录
  target_include_directories(${PROJECT_NAME}_tutorial_test PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>
  )
  # 如果测试需要链接本地库，添加以下语句，将 name_of_local_library 替换为实际库名
  target_link_libraries(${PROJECT_NAME}_tutorial_test name_of_local_library)
endif()
```

> **最佳实践**：测试相关代码建议都放在 `if(BUILD_TESTING)` 块内，这样可以避免在非测试构建时编译测试代码，提高构建效率。

### 5. 运行测试和特殊命令

C++ 包的测试运行和结果查看方法使用 `colcon test` 和 `colcon test-result` 命令。此外，还有一些特殊命令可以满足不同的测试需求：

- **传递参数给 GTest**：可以通过 `--ctest-args` 给 GTest 传递参数，例如只运行指定测试：
  ```bash
  colcon test --packages-select <包名> --ctest-args -R test_name
  ```

- **实时查看测试输出**：默认情况下，`colcon test` 不会实时显示测试输出，要实时查看测试输出，可添加以下参数：
  ```bash
  colcon test --event-handlers console_cohesion+
  ```

### 6. 使用 ROS Build Farm 测试你的代码

ROS 2 Build Farm（构建农场）是一个自动化构建和测试系统，它不仅能自动构建二进制包，还能在 PR（Pull Request）合并前自动编译和运行所有测试，确保代码质量。

要启用 PR 测试，需要满足以下条件：

1. GitHub 用户 `@ros-pull-request-builder` 有权访问仓库。
2. 仓库已设置 webhook。
3. 包已在 rosdistro 中编入索引。
4. `test_pull_requests` 标志为 true。

**设置方法简述**：

- 在 GitHub 组织或仓库设置中邀请 `ros-pull-request-builder` 用户。
- 配置 webhook，Payload URL 填写 `https://build.ros2.org/ghprbhook/`，并勾选"问题评论"和"拉取请求"事件。
- 在 rosdistro 的 distribution.yaml 中为对应包设置 `test_pull_requests: true`。

> 详细配置方法和注意事项可参考 [REP 143](https://www.ros.org/reps/rep-0143.html) 及 rosdistro 官方文档。

## 二、ROS 2 测试体系详解

### 1. ROS 2 通信机制测试

#### 1.1 C++ 话题通信测试

使用 `rclcpp::test` 工具测试话题消息接收：

```cpp
#include <gtest/gtest.h>
#include <rclcpp/rclcpp.hpp>
#include <std_msgs/msg/string.hpp>
#include <memory>

class TopicTest : public ::testing::Test {
protected:
  void SetUp() override {
    rclcpp::init(0, nullptr);
    node = std::make_shared<rclcpp::Node>("test_node");
  }

  void TearDown() override {
    rclcpp::shutdown();
  }

  std::shared_ptr<rclcpp::Node> node;
};

TEST_F(TopicTest, TestTopicPublishSubscribe) {
  // 创建发布者
  auto publisher = node->create_publisher<std_msgs::msg::String>("test_topic", 10);
  
  // 创建订阅者并等待消息
  std_msgs::msg::String received_msg;
  auto subscription = node->create_subscription<std_msgs::msg::String>(
    "test_topic", 10,
    [&received_msg](const std_msgs::msg::String::SharedPtr msg) {
      received_msg = *msg;
    });

  // 发布测试消息
  auto test_msg = std_msgs::msg::String();
  test_msg.data = "Hello, ROS 2!";
  publisher->publish(test_msg);

  // 等待消息接收（最多等待5秒）
  auto start_time = std::chrono::steady_clock::now();
  while (received_msg.data.empty() && 
         std::chrono::steady_clock::now() - start_time < std::chrono::seconds(5)) {
    rclcpp::spin_some(node);
  }

  // 验证消息内容
  EXPECT_EQ(received_msg.data, "Hello, ROS 2!");
}

int main(int argc, char** argv) {
  testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}
```

#### 1.2 服务响应测试

测试服务是否正确响应：

```cpp
#include <gtest/gtest.h>
#include <rclcpp/rclcpp.hpp>
#include <example_interfaces/srv/add_two_ints.hpp>
#include <memory>

class ServiceTest : public ::testing::Test {
protected:
  void SetUp() override {
    rclcpp::init(0, nullptr);
    node = std::make_shared<rclcpp::Node>("service_test_node");
  }

  void TearDown() override {
    rclcpp::shutdown();
  }

  std::shared_ptr<rclcpp::Node> node;
};

TEST_F(ServiceTest, TestServiceResponse) {
  // 创建服务客户端
  auto client = node->create_client<example_interfaces::srv::AddTwoInts>("add_two_ints");
  
  // 等待服务可用
  ASSERT_TRUE(client->wait_for_service(std::chrono::seconds(5)));

  // 创建请求
  auto request = std::make_shared<example_interfaces::srv::AddTwoInts::Request>();
  request->a = 5;
  request->b = 3;

  // 发送请求
  auto future = client->async_send_request(request);
  
  // 等待响应
  rclcpp::spin_until_future_complete(node, future, std::chrono::seconds(5));
  
  // 验证响应
  auto response = future.get();
  EXPECT_EQ(response->sum, 8);
}
```

#### 1.3 动作测试

```cpp
#include <gtest/gtest.h>
#include <rclcpp/rclcpp.hpp>
#include <example_interfaces/action/fibonacci.hpp>
#include <rclcpp_action/rclcpp_action.hpp>
#include <memory>

class ActionTest : public ::testing::Test {
protected:
  void SetUp() override {
    rclcpp::init(0, nullptr);
    node = std::make_shared<rclcpp::Node>("action_test_node");
  }

  void TearDown() override {
    rclcpp::shutdown();
  }

  std::shared_ptr<rclcpp::Node> node;
};

TEST_F(ActionTest, TestActionGoal) {
  // 创建动作客户端
  auto client = rclcpp_action::create_client<example_interfaces::action::Fibonacci>(
    node, "fibonacci");

  // 等待动作服务器可用
  ASSERT_TRUE(client->wait_for_action_server(std::chrono::seconds(5)));

  // 创建目标
  auto goal_msg = example_interfaces::action::Fibonacci::Goal();
  goal_msg.order = 10;

  // 发送目标
  auto goal_handle_future = client->async_send_goal(goal_msg);
  rclcpp::spin_until_future_complete(node, goal_handle_future, std::chrono::seconds(5));

  auto goal_handle = goal_handle_future.get();
  ASSERT_TRUE(goal_handle);

  // 等待结果
  auto result_future = client->async_get_result(goal_handle);
  rclcpp::spin_until_future_complete(node, result_future, std::chrono::seconds(10));

  auto result = result_future.get();
  EXPECT_EQ(result.result->sequence.size(), 10);
}
```

### 2. 集成测试与系统测试

#### 2.1 多节点集成测试

使用 `ament_add_integration_test` 组织多节点测试：

```cmake
if(BUILD_TESTING)
  find_package(ament_cmake REQUIRED)
  find_package(launch_testing_ament_cmake REQUIRED)
  
  # 添加集成测试
  ament_add_integration_test(
    test_integration
    TIMEOUT 60
    TARGET test_integration
    DEPENDENCIES
      my_publisher_node
      my_subscriber_node
  )
endif()
```

#### 2.2 Launch 文件系统测试

使用 `launch_testing` 框架编写系统级测试：

```cpp
#include <gtest/gtest.h>
#include <launch_testing/launch_testing.hpp>
#include <rclcpp/rclcpp.hpp>
#include <std_msgs/msg/string.hpp>

class TestSystemIntegration : public ::testing::Test {
protected:
  void SetUp() override {
    rclcpp::init(0, nullptr);
  }

  void TearDown() override {
    rclcpp::shutdown();
  }
};

TEST_F(TestSystemIntegration, TestSystemCommunication) {
  auto node = std::make_shared<rclcpp::Node>("test_node");
  
  // 创建发布者和订阅者
  auto publisher = node->create_publisher<std_msgs::msg::String>("test_topic", 10);
  std_msgs::msg::String received_msg;
  auto subscription = node->create_subscription<std_msgs::msg::String>(
    "test_topic", 10,
    [&received_msg](const std_msgs::msg::String::SharedPtr msg) {
      received_msg = *msg;
    });

  // 发布消息
  auto test_msg = std_msgs::msg::String();
  test_msg.data = "System test message";
  publisher->publish(test_msg);

  // 等待消息接收
  auto start_time = std::chrono::steady_clock::now();
  while (received_msg.data.empty() && 
         std::chrono::steady_clock::now() - start_time < std::chrono::seconds(10)) {
    rclcpp::spin_some(node);
  }

  EXPECT_EQ(received_msg.data, "System test message");
}
```

### 3. 测试覆盖率工具

#### 3.1 C++ 测试覆盖率

使用 `gcov` 和 `lcov` 生成覆盖率报告：

```bash
# 构建时启用覆盖率
colcon build --cmake-args -DCMAKE_BUILD_TYPE=Debug -DENABLE_COVERAGE=ON

# 运行测试
colcon test

# 生成覆盖率报告
lcov --capture --directory build/ --output-file coverage.info
lcov --remove coverage.info '/usr/*' --output-file coverage.info
genhtml coverage.info --output-directory coverage_report
```

在 `CMakeLists.txt` 中添加覆盖率支持：

```cmake
if(ENABLE_COVERAGE)
  set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -fprofile-arcs -ftest-coverage")
  set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -fprofile-arcs -ftest-coverage")
  set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} -fprofile-arcs -ftest-coverage")
endif()
```

### 4. ROS 2 特定测试工具

#### 4.1 ament_lint 系列工具

```bash
# 检查版权信息
colcon test --packages-select my_package --ctest-args -R ament_copyright

# 检查 C++ 代码规范
colcon test --packages-select my_package --ctest-args -R ament_cpplint

# 检查 xmllint
colcon test --packages-select my_package --ctest-args -R ament_xmllint

# 检查 uncrustify
colcon test --packages-select my_package --ctest-args -R ament_uncrustify
```

#### 4.2 配置 lint 工具

在 `package.xml` 中添加测试依赖：

```xml
<test_depend>ament_copyright</test_depend>
<test_depend>ament_cpplint</test_depend>
<test_depend>ament_xmllint</test_depend>
<test_depend>ament_uncrustify</test_depend>
```

## 三、ros2_tracing 深度跟踪分析

### 1. 自定义跟踪点

#### 1.1 在用户代码中添加跟踪点

```cpp
#include <tracetools/tracetools.h>

class MyAlgorithm {
public:
    void process_data() {
        // 添加自定义跟踪点
        TRACEPOINT(
            my_algorithm_start,
            "Algorithm processing started"
        );
        
        // 算法处理逻辑
        perform_computation();
        
        TRACEPOINT(
            my_algorithm_end,
            "Algorithm processing completed"
        );
    }
    
private:
    void perform_computation() {
        TRACEPOINT(
            computation_step,
            "Computing step %d", step_number
        );
        // 计算逻辑
    }
};
```

### 2. 多维度性能分析

#### 2.1 端到端延迟分析

```cpp
#include <tracetools_analysis/tracetools_analysis.hpp>
#include <chrono>

// 分析消息从发布到接收的延迟
std::vector<double> analyze_end_to_end_latency(const std::string& trace_path) {
    // 获取发布事件
    auto publish_events = tracetools_analysis::get_publish_events(trace_path);
    
    // 获取订阅回调事件
    auto callback_events = tracetools_analysis::get_callback_events(trace_path);
    
    // 计算端到端延迟
    std::vector<double> latencies;
    for (const auto& pub_event : publish_events) {
        for (const auto& cb_event : callback_events) {
            if (pub_event.topic_name == cb_event.topic_name &&
                pub_event.timestamp < cb_event.timestamp) {
                double latency = cb_event.timestamp - pub_event.timestamp;
                latencies.push_back(latency);
            }
        }
    }
    
    return latencies;
}
```

#### 2.2 线程调度分析

```cpp
std::vector<double> analyze_thread_scheduling(const std::string& trace_path) {
    // 获取线程调度事件
    auto scheduling_events = tracetools_analysis::get_scheduling_events(trace_path);
    
    // 分析 executor 调度延迟
    std::vector<double> executor_delays;
    for (const auto& event : scheduling_events) {
        if (event.thread_name.find("executor") != std::string::npos) {
            executor_delays.push_back(event.delay);
        }
    }
    
    return executor_delays;
}
```

### 3. 与其他工具结合

#### 3.1 导出为 CSV 格式

```cpp
#include <fstream>
#include <sstream>

void export_trace_to_csv(const std::string& trace_path, const std::string& output_file) {
    // 获取跟踪数据
    auto events = tracetools_analysis::get_all_events(trace_path);
    
    // 创建 CSV 文件
    std::ofstream csv_file(output_file);
    csv_file << "timestamp,event_type,thread_name,topic_name,duration\n";
    
    for (const auto& event : events) {
        csv_file << event.timestamp << ","
                 << event.event_type << ","
                 << event.thread_name << ","
                 << event.topic_name << ","
                 << event.duration << "\n";
    }
    
    csv_file.close();
}
```

## 四、日志记录高级功能

### 1. rosout 话题与日志关系

#### 1.1 查看全局日志

```bash
# 实时查看所有节点的日志
ros2 topic echo /rosout

# 过滤特定节点的日志
ros2 topic echo /rosout | grep "my_node"

# 查看日志级别
ros2 topic echo /rosout | grep "ERROR"
```

#### 1.2 禁用 rosout 话题

```cpp
// 在节点创建时禁用 rosout
auto node = std::make_shared<rclcpp::Node>(
    "my_node",
    rclcpp::NodeOptions().enable_rosout(false)
);
```

### 2. 日志轮转配置

#### 2.1 使用 logrotate

创建 `/etc/logrotate.d/ros2` 配置文件：

```
~/.ros/log/*.log {
    daily
    rotate 7
    compress
    delaycompress
    missingok
    notifempty
    create 644 $USER $USER
}
```

#### 2.2 使用 rcutils 配置

```bash
# 设置单个日志文件大小上限（字节）
export RCUTILS_LOGGING_MAX_OUTPUT_SIZE=10485760  # 10MB

# 设置保留的日志文件数量
export RCUTILS_LOGGING_MAX_FILES=5
```

### 3. 远程日志系统

#### 3.1 自定义日志输出处理器

```cpp
#include <rcutils/logging.h>

// 自定义日志处理器
void custom_log_handler(
    const rcutils_log_location_t * location,
    int severity,
    const char * name,
    rcutils_time_point_value_t timestamp,
    const char * format,
    va_list * args)
{
    // 发送日志到远程服务器
    char buffer[1024];
    vsnprintf(buffer, sizeof(buffer), format, *args);
    
    // 这里可以添加网络发送逻辑
    send_to_remote_server(severity, name, buffer);
}

// 注册自定义处理器
rcutils_logging_set_output_handler(custom_log_handler);
```

## 五、监控工具详解

### 1. rqt 工具集

#### 1.1 rqt_graph - 可视化节点通信拓扑

```bash
# 启动 rqt_graph
rqt_graph

# 或者直接指定插件
rqt --force-discover --standalone rqt_graph.ros_graph
```

#### 1.2 rqt_logger_level - 图形化调整日志级别

```bash
# 启动日志级别管理器
rqt_logger_level
```

#### 1.3 rqt_monitor - 监控话题统计信息

```bash
# 启动话题监控器
rqt_monitor
```

#### 1.4 rqt_reconfigure - 动态配置参数

```bash
# 启动参数重配置工具
rqt_reconfigure
```

### 2. 命令行监控工具深入用法

#### 2.1 话题频率监控

```bash
# 监控话题发布频率
ros2 topic hz /chatter

# 监控多个话题
ros2 topic hz /chatter /cmd_vel /odom

# 设置统计窗口大小
ros2 topic hz /chatter --window 10
```

#### 2.2 话题带宽监控

```bash
# 监控话题带宽使用
ros2 topic bw /chatter

# 监控多个话题带宽
ros2 topic bw /chatter /cmd_vel

# 设置统计窗口
ros2 topic bw /chatter --window 5
```

#### 2.3 服务调用测试

```bash
# 调用服务并查看响应
ros2 service call /add_two_ints example_interfaces/srv/AddTwoInts "{a: 5, b: 3}"

# 持续调用服务
ros2 service call /add_two_ints example_interfaces/srv/AddTwoInts "{a: 5, b: 3}" --repeat 10
```

#### 2.4 动作测试

```bash
# 发送动作目标
ros2 action send_goal /fibonacci example_interfaces/action/Fibonacci "{order: 10}"

# 发送目标并等待结果
ros2 action send_goal /fibonacci example_interfaces/action/Fibonacci "{order: 10}" --feedback

# 取消动作
ros2 action cancel_goal /fibonacci
```

### 3. ros2doctor 系统检查工具

```bash
# 运行完整系统检查
ros2 doctor

# 检查特定组件
ros2 doctor --report

# 检查网络配置
ros2 doctor --report-format html

# 检查环境变量
ros2 doctor --report-format markdown
```

## 六、主题统计与参数监控补充

### 1. C++ 版本的主题统计

```cpp
#include <rclcpp/rclcpp.hpp>
#include <rclcpp/subscription_options.hpp>
#include <std_msgs/msg/string.hpp>

class MinimalSubscriberWithTopicStatistics : public rclcpp::Node {
public:
    MinimalSubscriberWithTopicStatistics() : Node("minimal_subscriber_with_topic_statistics") {
        // 创建订阅选项
        rclcpp::SubscriptionOptions options;
        // 启用主题统计
        options.topic_stats_options.state = rclcpp::TopicStatisticsState::Enable;
        // 设置统计消息发布周期为 10 秒
        options.topic_stats_options.publish_period = std::chrono::seconds(10);
        
        // 创建订阅者
        subscription_ = this->create_subscription<std_msgs::msg::String>(
            "topic", 10,
            std::bind(&MinimalSubscriberWithTopicStatistics::topic_callback, this, std::placeholders::_1),
            options);
    }

private:
    void topic_callback(const std_msgs::msg::String::SharedPtr msg) {
        RCLCPP_INFO(this->get_logger(), "I heard: '%s'", msg->data.c_str());
    }

    rclcpp::Subscription<std_msgs::msg::String>::SharedPtr subscription_;
};

int main(int argc, char** argv) {
    rclcpp::init(argc, argv);
    auto node = std::make_shared<MinimalSubscriberWithTopicStatistics>();
    rclcpp::spin(node);
    rclcpp::shutdown();
    return 0;
}
```

### 2. 参数事件话题监控

#### 2.1 直接订阅 /parameter_events 话题

```cpp
#include <rclcpp/rclcpp.hpp>
#include <rcl_interfaces/msg/parameter_event.hpp>

class ParameterMonitor : public rclcpp::Node {
public:
    ParameterMonitor() : Node("parameter_monitor") {
        // 订阅参数事件话题
        param_subscription_ = this->create_subscription<rcl_interfaces::msg::ParameterEvent>(
            "/parameter_events", 10,
            std::bind(&ParameterMonitor::parameter_callback, this, std::placeholders::_1));
    }

private:
    void parameter_callback(const rcl_interfaces::msg::ParameterEvent::SharedPtr event) {
        RCLCPP_INFO(this->get_logger(), 
            "Parameter event from node: %s", event->node.c_str());
        
        for (const auto& param : event->changed_parameters) {
            RCLCPP_INFO(this->get_logger(), 
                "Parameter changed: %s = %s", 
                param.name.c_str(), 
                param.value.string_value.c_str());
        }
    }

    rclcpp::Subscription<rcl_interfaces::msg::ParameterEvent>::SharedPtr param_subscription_;
};

int main(int argc, char** argv) {
    rclcpp::init(argc, argv);
    auto node = std::make_shared<ParameterMonitor>();
    rclcpp::spin(node);
    rclcpp::shutdown();
    return 0;
}
```

## 七、其他实用工具

### 1. ros2 bag 在测试与监控中的应用

#### 1.1 录制话题数据

```bash
# 录制所有话题
ros2 bag record -a

# 录制特定话题
ros2 bag record /chatter /cmd_vel

# 录制时设置存储格式
ros2 bag record -a --storage sqlite3

# 设置录制时长
ros2 bag record -a --duration 60
```

#### 1.2 回放数据测试

```bash
# 回放录制的数据
ros2 bag play my_recording

# 回放时设置播放速度
ros2 bag play my_recording --rate 2.0

# 循环回放
ros2 bag play my_recording --loop
```

#### 1.3 离线数据分析

```bash
# 查看录制信息
ros2 bag info my_recording

# 查看话题统计
ros2 bag info my_recording --show-topic-statistics

# 导出为其他格式
ros2 bag export my_recording --output-format csv
```

### 2. 持续集成（CI）配置示例

#### 2.1 GitHub Actions 配置

创建 `.github/workflows/ci.yml`：

```yaml
name: ROS 2 CI

on:
  push:
    branches: [ main, develop ]
  pull_request:
    branches: [ main ]

jobs:
  build-and-test:
    runs-on: ubuntu-20.04
    
    steps:
    - uses: actions/checkout@v3
    
    - name: Setup ROS 2
      uses: ros-tooling/setup-ros-docker@v0.3
      with:
        required-ros-distributions: humble
    
    - name: Install dependencies
      run: |
        rosdep update
        rosdep install --from-paths src --ignore-src -y
    
    - name: Build
      run: |
        colcon build --cmake-args -DCMAKE_BUILD_TYPE=Debug
    
    - name: Run tests
      run: |
        colcon test --event-handlers console_cohesion+
    
    - name: Generate test results
      run: |
        colcon test-result --all --verbose
    
    - name: Generate coverage report
      run: |
        colcon build --cmake-args -DCMAKE_BUILD_TYPE=Debug -DENABLE_COVERAGE=ON
        colcon test
        lcov --capture --directory build/ --output-file coverage.info
        lcov --remove coverage.info '/usr/*' --output-file coverage.info
        genhtml coverage.info --output-directory coverage_report
    
    - name: Upload coverage to Codecov
      uses: codecov/codecov-action@v3
      with:
        file: coverage.info
```

#### 2.2 GitLab CI 配置

创建 `.gitlab-ci.yml`：

```yaml
stages:
  - build
  - test
  - coverage

variables:
  ROS_DISTRO: "humble"

build:
  stage: build
  image: osrf/ros:humble-desktop
  script:
    - apt-get update && apt-get install -y python3-pip
    - pip3 install colcon-common-extensions
    - rosdep update
    - rosdep install --from-paths src --ignore-src -y
    - colcon build --cmake-args -DCMAKE_BUILD_TYPE=Debug

test:
  stage: test
  image: osrf/ros:humble-desktop
  script:
    - pip3 install colcon-common-extensions
    - colcon test --event-handlers console_cohesion+
    - colcon test-result --all --verbose
  artifacts:
    reports:
      junit: build/test_results/**/test_results.xml

coverage:
  stage: coverage
  image: osrf/ros:humble-desktop
  script:
    - pip3 install colcon-common-extensions lcov
    - colcon build --cmake-args -DCMAKE_BUILD_TYPE=Debug -DENABLE_COVERAGE=ON
    - colcon test
    - lcov --capture --directory build/ --output-file coverage.info
    - lcov --remove coverage.info '/usr/*' --output-file coverage.info
    - genhtml coverage.info --output-directory coverage_report
  artifacts:
    paths:
      - coverage_report/
    expire_in: 1 week
```

### 3. 版本兼容性说明

#### 3.1 ROS 2 发行版差异

| 功能 | Humble | Iron | Rolling |
|------|--------|------|---------|
| ros2 trace | 基础功能 | 完整功能 | 最新功能 |
| 自定义跟踪点 | 部分支持 | 完整支持 | 完整支持 |
| 参数事件 | 完整支持 | 完整支持 | 完整支持 |
| 主题统计 | 完整支持 | 完整支持 | 完整支持 |

#### 3.2 工具版本要求

```bash
# 检查 ROS 2 版本
ros2 --version

# 检查工具版本
ros2 trace --version
ros2 bag --version
rqt --version
```

---

通过以上内容，我们全面介绍了 ROS 2 的 C++ 测试、跟踪、日志记录和监控体系。这些工具和技术是构建高质量 ROS 2 C++ 应用程序的基础，掌握它们可以显著提高开发效率和系统可靠性。建议在实际项目中根据具体需求选择合适的工具组合，并建立完善的测试和监控流程。 