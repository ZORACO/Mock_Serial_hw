cmake_minimum_required(VERSION 3.8)
project(mock_serial_hw)
if(NOT CMAKE_CXX_STANDARD)
  set(CMAKE_CXX_STANDARD 17)
endif()
find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(rclcpp_lifecycle REQUIRED)
find_package(hardware_interface REQUIRED)
find_package(pluginlib REQUIRED)
find_package(ros2_control REQUIRED)
find_package(urdf REQUIRED)
include_directories(include)
add_library(mock_serial_system SHARED
  src/mock_serial_system.cpp
  src/mock_driver.cpp
)
ament_target_dependencies(mock_serial_system
  rclcpp rclcpp_lifecycle hardware_interface pluginlib ros2_control urdf
)
pluginlib_export_plugin_description_file(hardware_interface mock_serial_hw.xml)
install(TARGETS mock_serial_system LIBRARY DESTINATION lib)
install(DIRECTORY include/ DESTINATION include)
install(DIRECTORY config DESTINATION share/${PROJECT_NAME})
install(DIRECTORY urdf DESTINATION share/${PROJECT_NAME})
install(DIRECTORY launch DESTINATION share/${PROJECT_NAME})
install(FILES mock_serial_hw.xml DESTINATION share/${PROJECT_NAME})
ament_package()


# cmake_minimum_required(VERSION 3.8)
# project(mock_serial_hw)

# # Compiler settings
# if(NOT CMAKE_CXX_STANDARD)
#   set(CMAKE_CXX_STANDARD 17)
# endif()

# # Dependencies
# find_package(ament_cmake REQUIRED)
# find_package(rclcpp REQUIRED)
# find_package(rclcpp_lifecycle REQUIRED)
# find_package(hardware_interface REQUIRED)
# find_package(pluginlib REQUIRED)
# find_package(ros2_control REQUIRED)
# find_package(urdf REQUIRED)

# include_directories(include)

# # Build hardware interface plugin
# add_library(mock_serial_hw SHARED
#   src/mock_serial_system.cpp
#   src/mock_driver.cpp
# )

# ament_target_dependencies(mock_serial_hw
#   rclcpp
#   rclcpp_lifecycle
#   hardware_interface
#   pluginlib
#   ros2_control
#   urdf
# )

# # Export plugin
# pluginlib_export_plugin_description_file(
#   hardware_interface
#   mock_serial_hw_plugins.xml
# )

# # Install library
# install(
#   TARGETS mock_serial_hw
#   LIBRARY DESTINATION lib
# )

# # Install includes, configs, launch, urdf
# install(DIRECTORY include/ DESTINATION include)
# install(DIRECTORY config DESTINATION share/${PROJECT_NAME})
# install(DIRECTORY launch DESTINATION share/${PROJECT_NAME})
# install(DIRECTORY urdf DESTINATION share/${PROJECT_NAME})

# # Install plugin XML
# install(FILES mock_serial_hw_plugins.xml DESTINATION share/${PROJECT_NAME})

# ament_package()