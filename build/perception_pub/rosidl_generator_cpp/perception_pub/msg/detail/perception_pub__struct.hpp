// generated from rosidl_generator_cpp/resource/idl__struct.hpp.em
// with input from perception_pub:msg/PerceptionPub.idl
// generated code does not contain a copyright notice

#ifndef PERCEPTION_PUB__MSG__DETAIL__PERCEPTION_PUB__STRUCT_HPP_
#define PERCEPTION_PUB__MSG__DETAIL__PERCEPTION_PUB__STRUCT_HPP_

#include <algorithm>
#include <array>
#include <cstdint>
#include <memory>
#include <string>
#include <vector>

#include "rosidl_runtime_cpp/bounded_vector.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


// Include directives for member types
// Member 'header'
#include "std_msgs/msg/detail/header__struct.hpp"

#ifndef _WIN32
# define DEPRECATED__perception_pub__msg__PerceptionPub __attribute__((deprecated))
#else
# define DEPRECATED__perception_pub__msg__PerceptionPub __declspec(deprecated)
#endif

namespace perception_pub
{

namespace msg
{

// message struct
template<class ContainerAllocator>
struct PerceptionPub_
{
  using Type = PerceptionPub_<ContainerAllocator>;

  explicit PerceptionPub_(rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  : header(_init)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->distance = 0.0;
      this->angle_normal = 0.0;
      this->angle_tangential = 0.0;
      this->angular_velocity_normal = 0.0;
      this->angular_velocity_tangential = 0.0;
    }
  }

  explicit PerceptionPub_(const ContainerAllocator & _alloc, rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  : header(_alloc, _init)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->distance = 0.0;
      this->angle_normal = 0.0;
      this->angle_tangential = 0.0;
      this->angular_velocity_normal = 0.0;
      this->angular_velocity_tangential = 0.0;
    }
  }

  // field types and members
  using _header_type =
    std_msgs::msg::Header_<ContainerAllocator>;
  _header_type header;
  using _distance_type =
    double;
  _distance_type distance;
  using _angle_normal_type =
    double;
  _angle_normal_type angle_normal;
  using _angle_tangential_type =
    double;
  _angle_tangential_type angle_tangential;
  using _angular_velocity_normal_type =
    double;
  _angular_velocity_normal_type angular_velocity_normal;
  using _angular_velocity_tangential_type =
    double;
  _angular_velocity_tangential_type angular_velocity_tangential;

  // setters for named parameter idiom
  Type & set__header(
    const std_msgs::msg::Header_<ContainerAllocator> & _arg)
  {
    this->header = _arg;
    return *this;
  }
  Type & set__distance(
    const double & _arg)
  {
    this->distance = _arg;
    return *this;
  }
  Type & set__angle_normal(
    const double & _arg)
  {
    this->angle_normal = _arg;
    return *this;
  }
  Type & set__angle_tangential(
    const double & _arg)
  {
    this->angle_tangential = _arg;
    return *this;
  }
  Type & set__angular_velocity_normal(
    const double & _arg)
  {
    this->angular_velocity_normal = _arg;
    return *this;
  }
  Type & set__angular_velocity_tangential(
    const double & _arg)
  {
    this->angular_velocity_tangential = _arg;
    return *this;
  }

  // constant declarations

  // pointer types
  using RawPtr =
    perception_pub::msg::PerceptionPub_<ContainerAllocator> *;
  using ConstRawPtr =
    const perception_pub::msg::PerceptionPub_<ContainerAllocator> *;
  using SharedPtr =
    std::shared_ptr<perception_pub::msg::PerceptionPub_<ContainerAllocator>>;
  using ConstSharedPtr =
    std::shared_ptr<perception_pub::msg::PerceptionPub_<ContainerAllocator> const>;

  template<typename Deleter = std::default_delete<
      perception_pub::msg::PerceptionPub_<ContainerAllocator>>>
  using UniquePtrWithDeleter =
    std::unique_ptr<perception_pub::msg::PerceptionPub_<ContainerAllocator>, Deleter>;

  using UniquePtr = UniquePtrWithDeleter<>;

  template<typename Deleter = std::default_delete<
      perception_pub::msg::PerceptionPub_<ContainerAllocator>>>
  using ConstUniquePtrWithDeleter =
    std::unique_ptr<perception_pub::msg::PerceptionPub_<ContainerAllocator> const, Deleter>;
  using ConstUniquePtr = ConstUniquePtrWithDeleter<>;

  using WeakPtr =
    std::weak_ptr<perception_pub::msg::PerceptionPub_<ContainerAllocator>>;
  using ConstWeakPtr =
    std::weak_ptr<perception_pub::msg::PerceptionPub_<ContainerAllocator> const>;

  // pointer types similar to ROS 1, use SharedPtr / ConstSharedPtr instead
  // NOTE: Can't use 'using' here because GNU C++ can't parse attributes properly
  typedef DEPRECATED__perception_pub__msg__PerceptionPub
    std::shared_ptr<perception_pub::msg::PerceptionPub_<ContainerAllocator>>
    Ptr;
  typedef DEPRECATED__perception_pub__msg__PerceptionPub
    std::shared_ptr<perception_pub::msg::PerceptionPub_<ContainerAllocator> const>
    ConstPtr;

  // comparison operators
  bool operator==(const PerceptionPub_ & other) const
  {
    if (this->header != other.header) {
      return false;
    }
    if (this->distance != other.distance) {
      return false;
    }
    if (this->angle_normal != other.angle_normal) {
      return false;
    }
    if (this->angle_tangential != other.angle_tangential) {
      return false;
    }
    if (this->angular_velocity_normal != other.angular_velocity_normal) {
      return false;
    }
    if (this->angular_velocity_tangential != other.angular_velocity_tangential) {
      return false;
    }
    return true;
  }
  bool operator!=(const PerceptionPub_ & other) const
  {
    return !this->operator==(other);
  }
};  // struct PerceptionPub_

// alias to use template instance with default allocator
using PerceptionPub =
  perception_pub::msg::PerceptionPub_<std::allocator<void>>;

// constant definitions

}  // namespace msg

}  // namespace perception_pub

#endif  // PERCEPTION_PUB__MSG__DETAIL__PERCEPTION_PUB__STRUCT_HPP_
