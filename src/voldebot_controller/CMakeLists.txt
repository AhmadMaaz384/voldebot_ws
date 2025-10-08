cmake_minimum_required(VERSION 3.8)
project(voldebot_controller)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

set(THIS_PACKAGE_INCLUDE_DEPENDS
  hardware_interface
  pluginlib
  rclcpp
  rclcpp_lifecycle
)

find_package(ament_cmake REQUIRED)
foreach(Dependency IN ITEMS ${THIS_PACKAGE_INCLUDE_DEPENDS})
  find_package(${Dependency} REQUIRED)
endforeach()

add_library(
  voldebot_controller
  SHARED
  hardware/voldebot_system.cpp
)
target_compile_features(voldebot_controller PUBLIC cxx_std_17)
target_include_directories(voldebot_controller PUBLIC
$<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/hardware/include>
$<INSTALL_INTERFACE:include/voldebot_controller>
)
ament_target_dependencies(
  voldebot_controller PUBLIC
  ${THIS_PACKAGE_INCLUDE_DEPENDS}
)

target_link_libraries(voldebot_controller PUBLIC serial)

target_compile_definitions(${PROJECT_NAME} PRIVATE "VOLDEBOT_CONTROLLER_BUILDING_DLL")


pluginlib_export_plugin_description_file(hardware_interface voldebot_controller.xml)

install(
  DIRECTORY hardware/include/
  DESTINATION share/${PROJECT_NAME}/
)
install(
  DIRECTORY hardware/config
  DESTINATION share/${PROJECT_NAME}/hardware
)


install(
  DIRECTORY launch 
  DESTINATION share/${PROJECT_NAME}/
)

install(TARGETS voldebot_controller
  EXPORT export_voldebot_controller
  ARCHIVE DESTINATION lib
  LIBRARY DESTINATION lib
  RUNTIME DESTINATION bin
)

if(BUILD_TESTING)
  find_package(ament_cmake_gtest REQUIRED)
endif()

ament_export_targets(export_voldebot_controller HAS_LIBRARY_TARGET)
ament_export_dependencies(${THIS_PACKAGE_INCLUDE_DEPENDS})
ament_package()
