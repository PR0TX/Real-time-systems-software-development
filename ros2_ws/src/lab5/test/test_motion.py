import os
import unittest

from ament_index_python.packages import get_package_share_path
from launch import LaunchDescription
from launch.actions import IncludeLaunchDescription, SetEnvironmentVariable
from launch.launch_description_sources import PythonLaunchDescriptionSource
from launch_ros.actions import Node
from launch_testing.actions import ReadyToTest
from launch_testing.asserts import assertExitCodes


def generate_test_description():
    simulation = get_package_share_path('lab5') / 'launch' / 'simulation.launch.py'
    motion_test = Node(package='lab5', executable='motion_test', output='screen')
    return LaunchDescription([
        SetEnvironmentVariable('GZ_PARTITION', f'lab5_test_{os.getpid()}'),
        IncludeLaunchDescription(
            PythonLaunchDescriptionSource(str(simulation)),
            launch_arguments={'gui': 'false'}.items(),
        ),
        motion_test,
        ReadyToTest(),
    ]), {'motion_test': motion_test}


class TestHeadlessMotion(unittest.TestCase):
    def test_robot_moves_forward(self, proc_info, motion_test):
        proc_info.assertWaitForShutdown(process=motion_test, timeout=60)
        assertExitCodes(proc_info, process=motion_test)
