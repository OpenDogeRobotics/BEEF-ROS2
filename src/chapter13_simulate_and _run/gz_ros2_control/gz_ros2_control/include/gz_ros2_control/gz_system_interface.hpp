// Copyright 2021 Open Source Robotics Foundation, Inc.
//
// Licensed under the Apache License, Version 2.0 (the "License");
// you may not use this file except in compliance with the License.
// You may obtain a copy of the License at
//
//     http://www.apache.org/licenses/LICENSE-2.0
//
// Unless required by applicable law or agreed to in writing, software
// distributed under the License is distributed on an "AS IS" BASIS,
// WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
// See the License for the specific language governing permissions and
// limitations under the License.


#ifndef GZ_ROS2_CONTROL__GZ_SYSTEM_INTERFACE_HPP_
#define GZ_ROS2_CONTROL__GZ_SYSTEM_INTERFACE_HPP_

#include <map>
#include <memory>
#include <string>
#include <vector>

#include <gz/sim/System.hh>
namespace sim = gz::sim;

#include <hardware_interface/system_interface.hpp>
#include <hardware_interface/types/hardware_interface_type_values.hpp>

#include <rclcpp/rclcpp.hpp>

namespace gz_ros2_control
{

/// \brief 这个类允许我们轻松处理标志，而不是使用字符串
///
/// 例如
/// enum ControlMethod_
/// {
///   NONE      = 0,
///   POSITION  = (1 << 0),
///   VELOCITY  = (1 << 1),
///   EFFORT    = (1 << 2),
/// };
/// typedef SafeEnum<enum ControlMethod_> ControlMethod;
///
/// ControlMethod foo;
/// foo |= POSITION  // Foo 具有激活的位置标志
/// foo & POSITION -> True  // 检查位置是否在标志中激活
/// foo & VELOCITY -> False  // 检查速度是否在标志中激活

template<class ENUM, class UNDERLYING = typename std::underlying_type<ENUM>::type>
class SafeEnum
{
public:
  SafeEnum()
  : mFlags(0) {}
  explicit SafeEnum(ENUM singleFlag)
  : mFlags(singleFlag) {}
  SafeEnum(const SafeEnum & original)
  : mFlags(original.mFlags) {}

  SafeEnum & operator|=(ENUM addValue) {mFlags |= addValue; return *this;}
  SafeEnum operator|(ENUM addValue) {SafeEnum result(*this); result |= addValue; return result;}
  SafeEnum & operator&=(ENUM maskValue) {mFlags &= maskValue; return *this;}
  SafeEnum operator&(ENUM maskValue) {SafeEnum result(*this); result &= maskValue; return result;}
  SafeEnum operator~() {SafeEnum result(*this); result.mFlags = ~result.mFlags; return result;}
  explicit operator bool() {return mFlags != 0;}

protected:
  UNDERLYING mFlags;
};

// SystemInterface 提供 API 级别的访问来读取和命令关节属性。
class GazeboSimSystemInterface
  : public hardware_interface::SystemInterface
{
public:
  /// \brief 初始化系统接口
  /// param[in] model_nh 指向 ros2 节点的指针
  /// param[in] joints 以关节名称为键的映射，值与 Gazebo 中的实体相关
  /// param[in] hardware_info 包含来自 URDF 数据的结构。
  /// param[in] _ecm 实体-组件管理器。
  /// param[in] update_rate 控制器更新频率
  virtual bool initSim(
    rclcpp::Node::SharedPtr & model_nh,
    std::map<std::string, sim::Entity> & joints,
    const hardware_interface::HardwareInfo & hardware_info,
    sim::EntityComponentManager & _ecm,
    unsigned int update_rate) = 0;

  // 用于控制关节的方法。
  enum ControlMethod_
  {
    NONE      = 0,
    POSITION  = (1 << 0),
    VELOCITY  = (1 << 1),
    EFFORT    = (1 << 2),
  };

  typedef SafeEnum<enum ControlMethod_> ControlMethod;

protected:
  rclcpp::Node::SharedPtr nh_;
};

}  // namespace gz_ros2_control

#endif  // GZ_ROS2_CONTROL__GZ_SYSTEM_INTERFACE_HPP_
