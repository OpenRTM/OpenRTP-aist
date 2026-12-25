cmake_minimum_required(VERSION 3.8)
project(eval5_robot_cpp_pkg_interfaces)

# Core dependencies
find_package(ament_cmake REQUIRED)
find_package(rosidl_default_generators REQUIRED)

# Custom interface dependencies
find_package(builtin_interfaces REQUIRED)
find_package(std_msgs REQUIRED)

# Action interface dependencies
find_package(action_msgs REQUIRED)
rosidl_generate_interfaces(${PROJECT_NAME}
  "msg/CustomStatus.msg"
  "srv/SetMode.srv"
  "action/MoveToTarget.action"
  DEPENDENCIES builtin_interfaces std_msgs action_msgs
)

install(DIRECTORY msg srv action DESTINATION share/${PROJECT_NAME})
install(
  FILES
    "${CMAKE_CURRENT_SOURCE_DIR}/../LICENSE"
    "${CMAKE_CURRENT_SOURCE_DIR}/../README.md"
  DESTINATION share/${PROJECT_NAME}
)

ament_package()
