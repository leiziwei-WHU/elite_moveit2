cmake_minimum_required(VERSION 3.8)
project(elite_control)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# find dependencies
find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(std_msgs REQUIRED)
find_package(moveit_ros_planning_interface REQUIRED)
find_package(moveit_visual_tools REQUIRED)

# Add components loader
add_executable(
  elite612_avoid_control_sample
  src/elite612_avoid_control_sample.cpp
)
target_include_directories(elite612_avoid_control_sample
    PUBLIC include)
ament_target_dependencies(elite612_avoid_control_sample 
    ${THIS_PACKAGE_DEPENDENCIES}
    rclcpp
    moveit_ros_planning_interface
    moveit_visual_tools)
install(TARGETS 
  elite612_avoid_control_sample
  DESTINATION lib/${PROJECT_NAME}
)


if(BUILD_TESTING)
  find_package(ament_lint_auto REQUIRED)
  # the following line skips the linter which checks for copyrights
  # comment the line when a copyright and license is added to all source files
  set(ament_cmake_copyright_FOUND TRUE)
  # the following line skips cpplint (only works in a git repo)
  # comment the line when this package is in a git repo and when
  # a copyright and license is added to all source files
  set(ament_cmake_cpplint_FOUND TRUE)
  ament_lint_auto_find_test_dependencies()
endif()

ament_package()

install(DIRECTORY include DESTINATION share/${PROJECT_NAME})
