cmake_minimum_required(VERSION 3.22)
project(fsm_node)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(std_msgs REQUIRED)

add_executable(fsm_node src/fsm_node.cpp)

ament_target_dependencies(fsm_node
  rclcpp
  std_msgs
)

install(TARGETS fsm_node
  DESTINATION lib/${PROJECT_NAME}
)

ament_package()

