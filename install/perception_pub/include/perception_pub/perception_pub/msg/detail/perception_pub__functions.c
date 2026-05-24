// generated from rosidl_generator_c/resource/idl__functions.c.em
// with input from perception_pub:msg/PerceptionPub.idl
// generated code does not contain a copyright notice
#include "perception_pub/msg/detail/perception_pub__functions.h"

#include <assert.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "rcutils/allocator.h"


// Include directives for member types
// Member `header`
#include "std_msgs/msg/detail/header__functions.h"

bool
perception_pub__msg__PerceptionPub__init(perception_pub__msg__PerceptionPub * msg)
{
  if (!msg) {
    return false;
  }
  // header
  if (!std_msgs__msg__Header__init(&msg->header)) {
    perception_pub__msg__PerceptionPub__fini(msg);
    return false;
  }
  // distance
  // angle_normal
  // angle_tangential
  // angular_velocity_normal
  // angular_velocity_tangential
  return true;
}

void
perception_pub__msg__PerceptionPub__fini(perception_pub__msg__PerceptionPub * msg)
{
  if (!msg) {
    return;
  }
  // header
  std_msgs__msg__Header__fini(&msg->header);
  // distance
  // angle_normal
  // angle_tangential
  // angular_velocity_normal
  // angular_velocity_tangential
}

bool
perception_pub__msg__PerceptionPub__are_equal(const perception_pub__msg__PerceptionPub * lhs, const perception_pub__msg__PerceptionPub * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  // header
  if (!std_msgs__msg__Header__are_equal(
      &(lhs->header), &(rhs->header)))
  {
    return false;
  }
  // distance
  if (lhs->distance != rhs->distance) {
    return false;
  }
  // angle_normal
  if (lhs->angle_normal != rhs->angle_normal) {
    return false;
  }
  // angle_tangential
  if (lhs->angle_tangential != rhs->angle_tangential) {
    return false;
  }
  // angular_velocity_normal
  if (lhs->angular_velocity_normal != rhs->angular_velocity_normal) {
    return false;
  }
  // angular_velocity_tangential
  if (lhs->angular_velocity_tangential != rhs->angular_velocity_tangential) {
    return false;
  }
  return true;
}

bool
perception_pub__msg__PerceptionPub__copy(
  const perception_pub__msg__PerceptionPub * input,
  perception_pub__msg__PerceptionPub * output)
{
  if (!input || !output) {
    return false;
  }
  // header
  if (!std_msgs__msg__Header__copy(
      &(input->header), &(output->header)))
  {
    return false;
  }
  // distance
  output->distance = input->distance;
  // angle_normal
  output->angle_normal = input->angle_normal;
  // angle_tangential
  output->angle_tangential = input->angle_tangential;
  // angular_velocity_normal
  output->angular_velocity_normal = input->angular_velocity_normal;
  // angular_velocity_tangential
  output->angular_velocity_tangential = input->angular_velocity_tangential;
  return true;
}

perception_pub__msg__PerceptionPub *
perception_pub__msg__PerceptionPub__create()
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  perception_pub__msg__PerceptionPub * msg = (perception_pub__msg__PerceptionPub *)allocator.allocate(sizeof(perception_pub__msg__PerceptionPub), allocator.state);
  if (!msg) {
    return NULL;
  }
  memset(msg, 0, sizeof(perception_pub__msg__PerceptionPub));
  bool success = perception_pub__msg__PerceptionPub__init(msg);
  if (!success) {
    allocator.deallocate(msg, allocator.state);
    return NULL;
  }
  return msg;
}

void
perception_pub__msg__PerceptionPub__destroy(perception_pub__msg__PerceptionPub * msg)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (msg) {
    perception_pub__msg__PerceptionPub__fini(msg);
  }
  allocator.deallocate(msg, allocator.state);
}


bool
perception_pub__msg__PerceptionPub__Sequence__init(perception_pub__msg__PerceptionPub__Sequence * array, size_t size)
{
  if (!array) {
    return false;
  }
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  perception_pub__msg__PerceptionPub * data = NULL;

  if (size) {
    data = (perception_pub__msg__PerceptionPub *)allocator.zero_allocate(size, sizeof(perception_pub__msg__PerceptionPub), allocator.state);
    if (!data) {
      return false;
    }
    // initialize all array elements
    size_t i;
    for (i = 0; i < size; ++i) {
      bool success = perception_pub__msg__PerceptionPub__init(&data[i]);
      if (!success) {
        break;
      }
    }
    if (i < size) {
      // if initialization failed finalize the already initialized array elements
      for (; i > 0; --i) {
        perception_pub__msg__PerceptionPub__fini(&data[i - 1]);
      }
      allocator.deallocate(data, allocator.state);
      return false;
    }
  }
  array->data = data;
  array->size = size;
  array->capacity = size;
  return true;
}

void
perception_pub__msg__PerceptionPub__Sequence__fini(perception_pub__msg__PerceptionPub__Sequence * array)
{
  if (!array) {
    return;
  }
  rcutils_allocator_t allocator = rcutils_get_default_allocator();

  if (array->data) {
    // ensure that data and capacity values are consistent
    assert(array->capacity > 0);
    // finalize all array elements
    for (size_t i = 0; i < array->capacity; ++i) {
      perception_pub__msg__PerceptionPub__fini(&array->data[i]);
    }
    allocator.deallocate(array->data, allocator.state);
    array->data = NULL;
    array->size = 0;
    array->capacity = 0;
  } else {
    // ensure that data, size, and capacity values are consistent
    assert(0 == array->size);
    assert(0 == array->capacity);
  }
}

perception_pub__msg__PerceptionPub__Sequence *
perception_pub__msg__PerceptionPub__Sequence__create(size_t size)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  perception_pub__msg__PerceptionPub__Sequence * array = (perception_pub__msg__PerceptionPub__Sequence *)allocator.allocate(sizeof(perception_pub__msg__PerceptionPub__Sequence), allocator.state);
  if (!array) {
    return NULL;
  }
  bool success = perception_pub__msg__PerceptionPub__Sequence__init(array, size);
  if (!success) {
    allocator.deallocate(array, allocator.state);
    return NULL;
  }
  return array;
}

void
perception_pub__msg__PerceptionPub__Sequence__destroy(perception_pub__msg__PerceptionPub__Sequence * array)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (array) {
    perception_pub__msg__PerceptionPub__Sequence__fini(array);
  }
  allocator.deallocate(array, allocator.state);
}

bool
perception_pub__msg__PerceptionPub__Sequence__are_equal(const perception_pub__msg__PerceptionPub__Sequence * lhs, const perception_pub__msg__PerceptionPub__Sequence * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  if (lhs->size != rhs->size) {
    return false;
  }
  for (size_t i = 0; i < lhs->size; ++i) {
    if (!perception_pub__msg__PerceptionPub__are_equal(&(lhs->data[i]), &(rhs->data[i]))) {
      return false;
    }
  }
  return true;
}

bool
perception_pub__msg__PerceptionPub__Sequence__copy(
  const perception_pub__msg__PerceptionPub__Sequence * input,
  perception_pub__msg__PerceptionPub__Sequence * output)
{
  if (!input || !output) {
    return false;
  }
  if (output->capacity < input->size) {
    const size_t allocation_size =
      input->size * sizeof(perception_pub__msg__PerceptionPub);
    rcutils_allocator_t allocator = rcutils_get_default_allocator();
    perception_pub__msg__PerceptionPub * data =
      (perception_pub__msg__PerceptionPub *)allocator.reallocate(
      output->data, allocation_size, allocator.state);
    if (!data) {
      return false;
    }
    // If reallocation succeeded, memory may or may not have been moved
    // to fulfill the allocation request, invalidating output->data.
    output->data = data;
    for (size_t i = output->capacity; i < input->size; ++i) {
      if (!perception_pub__msg__PerceptionPub__init(&output->data[i])) {
        // If initialization of any new item fails, roll back
        // all previously initialized items. Existing items
        // in output are to be left unmodified.
        for (; i-- > output->capacity; ) {
          perception_pub__msg__PerceptionPub__fini(&output->data[i]);
        }
        return false;
      }
    }
    output->capacity = input->size;
  }
  output->size = input->size;
  for (size_t i = 0; i < input->size; ++i) {
    if (!perception_pub__msg__PerceptionPub__copy(
        &(input->data[i]), &(output->data[i])))
    {
      return false;
    }
  }
  return true;
}
