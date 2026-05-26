from launch import LaunchDescription
from launch.actions import DeclareLaunchArgument, ExecuteProcess
from launch.substitutions import LaunchConfiguration, PathJoinSubstitution
from launch_ros.actions import Node
from launch_ros.substitutions import FindPackageShare


def generate_launch_description():
    pkg_share = FindPackageShare(package='multi_sensor_interface')
    world_file = PathJoinSubstitution([pkg_share, 'worlds', 'multi_sensor.world'])
    urdf_file = PathJoinSubstitution([pkg_share, 'urdf', 'four_wheel_robot_with_sensors.urdf'])
    config_file = PathJoinSubstitution([pkg_share, 'config', 'sensor_config.yaml'])

    return LaunchDescription([
        DeclareLaunchArgument('world', default_value=world_file, description='Gazebo world file'),
        DeclareLaunchArgument('urdf', default_value=urdf_file, description='Robot URDF file'),
        DeclareLaunchArgument('params', default_value=config_file, description='Sensor parameter file'),

        ExecuteProcess(
            cmd=['gzserver', '--verbose', LaunchConfiguration('world'), '-s', 'libgazebo_ros_init.so', '-s', 'libgazebo_ros_factory.so'],
            output='screen'
        ),
        ExecuteProcess(
            cmd=['gazebo',world_file],
            output='screen'
        ),

        Node(
            package='gazebo_ros',
            executable='spawn_entity.py',
            output='screen',
            arguments=['-file', LaunchConfiguration('urdf'), '-entity', 'four_wheel_robot']
        ),

        Node(
            package='multi_sensor_interface',
            executable='camera_processor',
            output='screen',
            parameters=[LaunchConfiguration('params')]
        ),

        Node(
            package='multi_sensor_interface',
            executable='lidar_processor',
            output='screen',
            parameters=[LaunchConfiguration('params')]
        ),

        Node(
            package='multi_sensor_interface',
            executable='imu_monitor',
            output='screen',
            parameters=[LaunchConfiguration('params')]
        ),
    ])
