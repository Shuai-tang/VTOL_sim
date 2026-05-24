// generated from rosidl_generator_cpp/resource/idl__builder.hpp.em
// with input from perception_pub:msg/PerceptionPub.idl
// generated code does not contain a copyright notice

#ifndef PERCEPTION_PUB__MSG__DETAIL__PERCEPTION_PUB__BUILDER_HPP_
#define PERCEPTION_PUB__MSG__DETAIL__PERCEPTION_PUB__BUILDER_HPP_

#include <algorithm>
#include <utility>

#include "perception_pub/msg/detail/perception_pub__struct.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


namespace perception_pub
{

namespace msg
{

namespace builder
{

class Init_PerceptionPub_angular_velocity_tangential
{
public:
  explicit Init_PerceptionPub_angular_velocity_tangential(::perception_pub::msg::PerceptionPub & msg)
  : msg_(msg)
  {}
  ::perception_pub::msg::PerceptionPub angular_velocity_tangential(::perception_pub::msg::PerceptionPub::_angular_velocity_tangential_type arg)
  {
    msg_.angular_velocity_tangential = std::move(arg);
    return std::move(msg_);
  }

private:
  ::perception_pub::msg::PerceptionPub msg_;
};

class Init_PerceptionPub_angular_velocity_normal
{
public:
  explicit Init_PerceptionPub_angular_velocity_normal(::perception_pub::msg::PerceptionPub & msg)
  : msg_(msg)
  {}
  Init_PerceptionPub_angular_velocity_tangential angular_velocity_normal(::perception_pub::msg::PerceptionPub::_angular_velocity_normal_type arg)
  {
    msg_.angular_velocity_normal = std::move(arg);
    return Init_PerceptionPub_angular_velocity_tangential(msg_);
  }

private:
  ::perception_pub::msg::PerceptionPub msg_;
};

class Init_PerceptionPub_angle_tangential
{
public:
  explicit Init_PerceptionPub_angle_tangential(::perception_pub::msg::PerceptionPub & msg)
  : msg_(msg)
  {}
  Init_PerceptionPub_angular_velocity_normal angle_tangential(::perception_pub::msg::PerceptionPub::_angle_tangential_type arg)
  {
    msg_.angle_tangential = std::move(arg);
    return Init_PerceptionPub_angular_velocity_normal(msg_);
  }

private:
  ::perception_pub::msg::PerceptionPub msg_;
};

class Init_PerceptionPub_angle_normal
{
public:
  explicit Init_PerceptionPub_angle_normal(::perception_pub::msg::PerceptionPub & msg)
  : msg_(msg)
  {}
  Init_PerceptionPub_angle_tangential angle_normal(::perception_pub::msg::PerceptionPub::_angle_normal_type arg)
  {
    msg_.angle_normal = std::move(arg);
    return Init_PerceptionPub_angle_tangential(msg_);
  }

private:
  ::perception_pub::msg::PerceptionPub msg_;
};

class Init_PerceptionPub_distance
{
public:
  explicit Init_PerceptionPub_distance(::perception_pub::msg::PerceptionPub & msg)
  : msg_(msg)
  {}
  Init_PerceptionPub_angle_normal distance(::perception_pub::msg::PerceptionPub::_distance_type arg)
  {
    msg_.distance = std::move(arg);
    return Init_PerceptionPub_angle_normal(msg_);
  }

private:
  ::perception_pub::msg::PerceptionPub msg_;
};

class Init_PerceptionPub_header
{
public:
  Init_PerceptionPub_header()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_PerceptionPub_distance header(::perception_pub::msg::PerceptionPub::_header_type arg)
  {
    msg_.header = std::move(arg);
    return Init_PerceptionPub_distance(msg_);
  }

private:
  ::perception_pub::msg::PerceptionPub msg_;
};

}  // namespace builder

}  // namespace msg

template<typename MessageType>
auto build();

template<>
inline
auto build<::perception_pub::msg::PerceptionPub>()
{
  return perception_pub::msg::builder::Init_PerceptionPub_header();
}

}  // namespace perception_pub

#endif  // PERCEPTION_PUB__MSG__DETAIL__PERCEPTION_PUB__BUILDER_HPP_
