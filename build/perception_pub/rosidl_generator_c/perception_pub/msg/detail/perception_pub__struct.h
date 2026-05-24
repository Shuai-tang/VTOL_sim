// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from perception_pub:msg/PerceptionPub.idl
// generated code does not contain a copyright notice

#ifndef PERCEPTION_PUB__MSG__DETAIL__PERCEPTION_PUB__STRUCT_H_
#define PERCEPTION_PUB__MSG__DETAIL__PERCEPTION_PUB__STRUCT_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>


// Constants defined in the message

// Include directives for member types
// Member 'header'
#include "std_msgs/msg/detail/header__struct.h"

/// Struct defined in msg/PerceptionPub in the package perception_pub.
/**
  * Camera-to-target line-of-sight timestamp.
 */
typedef struct perception_pub__msg__PerceptionPub
{
  std_msgs__msg__Header header;
  /// Camera-to-target true distance in meters.
  double distance;
  /// Line-of-sight angle in radians.
  double angle_normal;
  double angle_tangential;
  /// Line-of-sight angular velocity in radians per second.
  /// normal
  double angular_velocity_normal;
  /// tangential
  double angular_velocity_tangential;
} perception_pub__msg__PerceptionPub;

// Struct for a sequence of perception_pub__msg__PerceptionPub.
typedef struct perception_pub__msg__PerceptionPub__Sequence
{
  perception_pub__msg__PerceptionPub * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} perception_pub__msg__PerceptionPub__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // PERCEPTION_PUB__MSG__DETAIL__PERCEPTION_PUB__STRUCT_H_
