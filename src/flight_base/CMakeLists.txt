cmake_minimum_required(VERSION 3.8)
project(flight_base)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

find_package(ament_cmake REQUIRED)
find_package(geometry_msgs REQUIRED)
find_package(mavros_msgs REQUIRED)
find_package(perception_pub REQUIRED)
find_package(rclcpp REQUIRED)
find_package(sensor_msgs REQUIRED)

add_library(flight_base
  src/flightBase.cpp
)
target_include_directories(flight_base PUBLIC
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
  $<INSTALL_INTERFACE:include>
)
target_compile_features(flight_base PUBLIC cxx_std_17)
ament_target_dependencies(flight_base
  geometry_msgs
  mavros_msgs
  perception_pub
  rclcpp
  sensor_msgs
)

install(TARGETS flight_base
  EXPORT export_flight_base
  ARCHIVE DESTINATION lib
  LIBRARY DESTINATION lib
  RUNTIME DESTINATION bin
)

install(DIRECTORY include/
  DESTINATION include
)

ament_export_targets(export_flight_base HAS_LIBRARY_TARGET)
ament_export_dependencies(
  geometry_msgs
  mavros_msgs
  perception_pub
  rclcpp
  sensor_msgs
)

ament_package()
