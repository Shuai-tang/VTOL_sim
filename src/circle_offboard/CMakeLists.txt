cmake_minimum_required(VERSION 3.8)
project(circle_offboard)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

find_package(ament_cmake REQUIRED)
find_package(flight_base REQUIRED)
find_package(rclcpp REQUIRED)

add_executable(circle_offboard_node
  src/circle_offboard.cpp
)
target_include_directories(circle_offboard_node PUBLIC
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
  $<INSTALL_INTERFACE:include>
)
target_compile_features(circle_offboard_node PUBLIC cxx_std_17)
ament_target_dependencies(circle_offboard_node
  flight_base
  rclcpp
)

install(TARGETS circle_offboard_node
  DESTINATION lib/${PROJECT_NAME}
)

install(DIRECTORY include/
  DESTINATION include
)

ament_package()
