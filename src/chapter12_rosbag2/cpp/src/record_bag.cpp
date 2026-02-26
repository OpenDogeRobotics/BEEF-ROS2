#include <rclcpp/rclcpp.hpp>
#include <rosbag2_cpp/writer.hpp>
#include <std_msgs/msg/string.hpp>
#include <chrono>
#include <memory>
#include <string>

using namespace std::chrono_literals;

class BagRecorder : public rclcpp::Node {
public:
  BagRecorder(const std::vector<std::string> & topics)
  : Node("bag_recorder"), topics_(topics) {
    writer_ = std::make_unique<rosbag2_cpp::Writer>();
    writer_->open("my_recorded_bag");
    for (const auto & topic : topics_) {
      auto sub = this->create_subscription<std_msgs::msg::String>(
        topic, 10,
        [this, topic](std_msgs::msg::String::SharedPtr msg) {
          writer_->write(msg, topic, "std_msgs/msg/String", this->now().nanoseconds());
        });
      subs_.push_back(sub);
    }
  }
private:
  std::vector<std::string> topics_;
  std::vector<rclcpp::Subscription<std_msgs::msg::String>::SharedPtr> subs_;
  std::unique_ptr<rosbag2_cpp::Writer> writer_;
};

int main(int argc, char ** argv)
{
  rclcpp::init(argc, argv);
  if (argc < 2) {
    std::cout << "用法: record_bag <topic1> <topic2> ..." << std::endl;
    return 1;
  }
  std::vector<std::string> topics;
  for (int i = 1; i < argc; ++i) {
    topics.push_back(argv[i]);
  }
  auto node = std::make_shared<BagRecorder>(topics);
  rclcpp::spin(node);
  rclcpp::shutdown();
  return 0;
} 