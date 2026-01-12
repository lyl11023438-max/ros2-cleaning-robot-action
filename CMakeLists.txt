cmake_minimum_required(VERSION 3.8)
project(clean_robot)

find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(geometry_msgs REQUIRED)

add_executable(clean_area_server
  src/clean_area_server.cpp
)

ament_target_dependencies(clean_area_server
  rclcpp
  geometry_msgs
)

install(TARGETS
  clean_area_server
  DESTINATION lib/${PROJECT_NAME}
)

ament_package()

