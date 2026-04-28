cmake_minimum_required(VERSION 3.0.2)
project(wsg_50_control_app)

find_package(catkin REQUIRED COMPONENTS
  roscpp
  std_msgs
  wsg_50_common
)

catkin_package(
  CATKIN_DEPENDS roscpp std_msgs wsg_50_common
)

include_directories(
  ${catkin_INCLUDE_DIRS}
)

add_executable(sine_motion_node src/sine_motion_node.cpp)
target_link_libraries(sine_motion_node ${catkin_LIBRARIES})

add_executable(linear_motion_node src/linear_motion_node.cpp)
target_link_libraries(linear_motion_node ${catkin_LIBRARIES})