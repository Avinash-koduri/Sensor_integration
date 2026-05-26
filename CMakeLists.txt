cmake_minimum_required(VERSION 3.16)
project(multi_sensor_interface VERSION 0.1.0 LANGUAGES CXX)

find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(sensor_msgs REQUIRED)
find_package(std_msgs REQUIRED)

include_directories(include)

add_executable(camera_processor src/camera_processor.cpp)
ament_target_dependencies(camera_processor rclcpp sensor_msgs std_msgs)

add_executable(lidar_processor src/lidar_processor.cpp)
ament_target_dependencies(lidar_processor rclcpp sensor_msgs std_msgs)

add_executable(imu_monitor src/imu_monitor.cpp)
ament_target_dependencies(imu_monitor rclcpp sensor_msgs std_msgs)

install(TARGETS
  camera_processor
  lidar_processor
  imu_monitor
  DESTINATION lib/${PROJECT_NAME}
)

install(DIRECTORY
  launch
  urdf
  worlds
  config
  DESTINATION share/${PROJECT_NAME}
)

ament_package()
