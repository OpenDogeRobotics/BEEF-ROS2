#include <rclcpp/rclcpp.hpp>
#include <rosbag2_cpp/reader.hpp>
#include <rosbag2_storage/storage_options.hpp>
#include <rosbag2_storage/serialized_bag_message.hpp>
#include <std_msgs/msg/string.hpp>
#include <memory>
#include <iostream>

int main(int argc, char ** argv)
{
  rclcpp::init(argc, argv);
  if (argc < 2) {
    std::cout << "用法: read_bag <bag文件路径>" << std::endl;
    return 1;
  }
  std::string bag_path = argv[1];
  rosbag2_cpp::Reader reader;
  rosbag2_storage::StorageOptions storage_options;
  storage_options.uri = bag_path;
  storage_options.storage_id = "sqlite3";
  reader.open(storage_options);
  while (reader.has_next()) {
    auto msg = reader.read_next();
    std::cout << "topic: " << msg->topic_name << ", timestamp: " << msg->time_stamp << std::endl;
  }
  rclcpp::shutdown();
  return 0;
} 