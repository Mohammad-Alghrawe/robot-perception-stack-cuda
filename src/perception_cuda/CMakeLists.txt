cmake_minimum_required(VERSION 3.22)
project(perception_cuda LANGUAGES CXX CUDA)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CUDA_STANDARD 17)
set(CMAKE_CUDA_STANDARD_REQUIRED ON)

find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(sensor_msgs REQUIRED)
find_package(std_msgs REQUIRED)
find_package(CUDAToolkit REQUIRED)

add_executable(perception_node
  src/perception_node.cpp
  src/depth_cuda.cu
)

set_target_properties(perception_node PROPERTIES
  CUDA_SEPARABLE_COMPILATION ON
)

target_link_libraries(perception_node
  CUDA::cudart
)

ament_target_dependencies(perception_node
  rclcpp
  sensor_msgs
  std_msgs
)

install(TARGETS perception_node
  DESTINATION lib/${PROJECT_NAME}
)

ament_package()

