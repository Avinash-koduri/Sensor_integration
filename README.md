# multi_sensor_interface

ROS 2 Jazzy C++ package for integrating Camera, LiDAR, and IMU sensors in Gazebo.

## Overview

This package provides:
- `camera_processor`: subscribes to `/camera/image_raw`, logs image resolution/frame info, and republishes to `/camera/processed`
- `lidar_processor`: subscribes to `/scan`, logs min/max ranges, filters invalid ranges, and republishes to `/scan/filtered`
- `imu_monitor`: subscribes to `/imu/data`, logs IMU frame/orientation/angular velocity, and republishes to `/imu/processed`

The package also includes a Gazebo-ready robot URDF with:
- Camera plugin: `libgazebo_ros_camera.so`
- LiDAR plugin: `libgazebo_ros_ray_sensor.so`
- IMU plugin: `libgazebo_ros_imu_sensor.so`

## Package Structure

- `package.xml` — ROS 2 package manifest
- `CMakeLists.txt` — build configuration
- `src/` — C++ node implementations
- `launch/` — Gazebo launch file
- `urdf/` — robot description with sensors
- `worlds/` — Gazebo world file
- `config/` — runtime topic mapping and sensor parameters

## Requirements

- ROS 2 Jazzy
- `ament_cmake`
- `gazebo_ros`
- `gazebo_ros_pkgs`
- `sensor_msgs`
- `std_msgs`

## Build

From the workspace root:

```bash
cd /home/avinash/Documents
colcon build --symlink-install --packages-select multi_sensor_interface
```

Then source the install setup:

```bash
source install/setup.bash
```

## Run in Gazebo

Launch the package:

```bash
ros2 launch multi_sensor_interface multi_sensor_interface_launch.py
```

This command:
- starts Gazebo with `multi_sensor.world`
- spawns the URDF robot defined in `urdf/four_wheel_robot_with_sensors.urdf`
- launches the camera, LiDAR, and IMU processing nodes

## Topics

Active topics used by this package:

- `/camera/image_raw`
- `/camera/processed`
- `/scan`
- `/scan/filtered`
- `/imu/data`
- `/imu/processed`

## Verification

After launching, verify nodes and topics:

```bash
ros2 node list
ros2 topic list
```

Inspect published sensor messages:

```bash
ros2 topic echo /camera/image_raw --once
ros2 topic echo /scan --once
ros2 topic echo /imu/data --once
```

## Notes

- Make sure Gazebo and ROS 2 Jazzy are installed and sourced.
- The URDF includes a minimal base link and sensor mounts for Gazebo simulation.
- If the robot fails to spawn, confirm the file paths and `gazebo_ros` plugins are available.
