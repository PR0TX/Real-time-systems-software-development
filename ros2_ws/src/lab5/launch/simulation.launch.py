from ament_index_python.packages import get_package_share_path
from launch import LaunchDescription
from launch.actions import AppendEnvironmentVariable, DeclareLaunchArgument, ExecuteProcess, Shutdown
from launch.conditions import IfCondition
from launch.substitutions import LaunchConfiguration
from launch_ros.actions import Node


def generate_launch_description():
    models = get_package_share_path('turtlebot3_gazebo') / 'models'
    bridge_config = get_package_share_path('lab5') / 'config' / 'bridge.yaml'

    return LaunchDescription([
        DeclareLaunchArgument('gui', default_value='false', choices=['true', 'false']),
        AppendEnvironmentVariable('GZ_SIM_RESOURCE_PATH', str(models)),
        ExecuteProcess(
            cmd=['gz', 'sim', '-r', '-s', 'empty.sdf'],
            name='gazebo_server',
            output='screen',
            on_exit=Shutdown(),
        ),
        ExecuteProcess(
            cmd=['gz', 'sim', '-g'],
            name='gazebo_gui',
            output='screen',
            condition=IfCondition(LaunchConfiguration('gui')),
        ),
        Node(
            package='ros_gz_sim',
            executable='create',
            arguments=[
                '-world', 'empty', '-name', 'burger', '-z', '0.01',
                '-file', str(models / 'turtlebot3_burger' / 'model.sdf'),
            ],
            output='screen',
        ),
        Node(
            package='ros_gz_bridge',
            executable='parameter_bridge',
            parameters=[{'config_file': str(bridge_config)}],
            output='screen',
        ),
    ])
