cmake_minimum_required(VERSION 3.8)
project(go2w_sport_example)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# find dependencies
find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(unitree_go REQUIRED)

# Include DDS headers
include_directories(/usr/local/include/ddscxx)
link_directories(/home/nubot/repository/unitree_ros2/cyclonedds_ws/install/cyclonedds/lib)

add_executable(sport_example src/sport_example.cpp)
target_include_directories(sport_example PUBLIC
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
  $<INSTALL_INTERFACE:include>)
target_compile_features(sport_example PUBLIC c_std_99 cxx_std_17)
ament_target_dependencies(
  sport_example
  "rclcpp"
  "unitree_go"
)

# Link libraries
target_link_libraries(sport_example 
  unitree_sdk2
  ddscxx
  ddsc
)

install(TARGETS sport_example
  DESTINATION lib/${PROJECT_NAME})

if(BUILD_TESTING)
  find_package(ament_lint_auto REQUIRED)
  set(ament_cmake_copyright_FOUND TRUE)
  set(ament_cmake_cpplint_FOUND TRUE)
  ament_lint_auto_find_test_dependencies()
endif()

ament_package()
