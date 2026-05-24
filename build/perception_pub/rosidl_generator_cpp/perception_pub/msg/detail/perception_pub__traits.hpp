// generated from rosidl_generator_cpp/resource/idl__traits.hpp.em
// with input from perception_pub:msg/PerceptionPub.idl
// generated code does not contain a copyright notice

#ifndef PERCEPTION_PUB__MSG__DETAIL__PERCEPTION_PUB__TRAITS_HPP_
#define PERCEPTION_PUB__MSG__DETAIL__PERCEPTION_PUB__TRAITS_HPP_

#include <stdint.h>

#include <sstream>
#include <string>
#include <type_traits>

#include "perception_pub/msg/detail/perception_pub__struct.hpp"
#include "rosidl_runtime_cpp/traits.hpp"

// Include directives for member types
// Member 'header'
#include "std_msgs/msg/detail/header__traits.hpp"

namespace perception_pub
{

namespace msg
{

inline void to_flow_style_yaml(
  const PerceptionPub & msg,
  std::ostream & out)
{
  out << "{";
  // member: header
  {
    out << "header: ";
    to_flow_style_yaml(msg.header, out);
    out << ", ";
  }

  // member: distance
  {
    out << "distance: ";
    rosidl_generator_traits::value_to_yaml(msg.distance, out);
    out << ", ";
  }

  // member: angle_normal
  {
    out << "angle_normal: ";
    rosidl_generator_traits::value_to_yaml(msg.angle_normal, out);
    out << ", ";
  }

  // member: angle_tangential
  {
    out << "angle_tangential: ";
    rosidl_generator_traits::value_to_yaml(msg.angle_tangential, out);
    out << ", ";
  }

  // member: angular_velocity_normal
  {
    out << "angular_velocity_normal: ";
    rosidl_generator_traits::value_to_yaml(msg.angular_velocity_normal, out);
    out << ", ";
  }

  // member: angular_velocity_tangential
  {
    out << "angular_velocity_tangential: ";
    rosidl_generator_traits::value_to_yaml(msg.angular_velocity_tangential, out);
  }
  out << "}";
}  // NOLINT(readability/fn_size)

inline void to_block_style_yaml(
  const PerceptionPub & msg,
  std::ostream & out, size_t indentation = 0)
{
  // member: header
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "header:\n";
    to_block_style_yaml(msg.header, out, indentation + 2);
  }

  // member: distance
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "distance: ";
    rosidl_generator_traits::value_to_yaml(msg.distance, out);
    out << "\n";
  }

  // member: angle_normal
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "angle_normal: ";
    rosidl_generator_traits::value_to_yaml(msg.angle_normal, out);
    out << "\n";
  }

  // member: angle_tangential
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "angle_tangential: ";
    rosidl_generator_traits::value_to_yaml(msg.angle_tangential, out);
    out << "\n";
  }

  // member: angular_velocity_normal
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "angular_velocity_normal: ";
    rosidl_generator_traits::value_to_yaml(msg.angular_velocity_normal, out);
    out << "\n";
  }

  // member: angular_velocity_tangential
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "angular_velocity_tangential: ";
    rosidl_generator_traits::value_to_yaml(msg.angular_velocity_tangential, out);
    out << "\n";
  }
}  // NOLINT(readability/fn_size)

inline std::string to_yaml(const PerceptionPub & msg, bool use_flow_style = false)
{
  std::ostringstream out;
  if (use_flow_style) {
    to_flow_style_yaml(msg, out);
  } else {
    to_block_style_yaml(msg, out);
  }
  return out.str();
}

}  // namespace msg

}  // namespace perception_pub

namespace rosidl_generator_traits
{

[[deprecated("use perception_pub::msg::to_block_style_yaml() instead")]]
inline void to_yaml(
  const perception_pub::msg::PerceptionPub & msg,
  std::ostream & out, size_t indentation = 0)
{
  perception_pub::msg::to_block_style_yaml(msg, out, indentation);
}

[[deprecated("use perception_pub::msg::to_yaml() instead")]]
inline std::string to_yaml(const perception_pub::msg::PerceptionPub & msg)
{
  return perception_pub::msg::to_yaml(msg);
}

template<>
inline const char * data_type<perception_pub::msg::PerceptionPub>()
{
  return "perception_pub::msg::PerceptionPub";
}

template<>
inline const char * name<perception_pub::msg::PerceptionPub>()
{
  return "perception_pub/msg/PerceptionPub";
}

template<>
struct has_fixed_size<perception_pub::msg::PerceptionPub>
  : std::integral_constant<bool, has_fixed_size<std_msgs::msg::Header>::value> {};

template<>
struct has_bounded_size<perception_pub::msg::PerceptionPub>
  : std::integral_constant<bool, has_bounded_size<std_msgs::msg::Header>::value> {};

template<>
struct is_message<perception_pub::msg::PerceptionPub>
  : std::true_type {};

}  // namespace rosidl_generator_traits

#endif  // PERCEPTION_PUB__MSG__DETAIL__PERCEPTION_PUB__TRAITS_HPP_
