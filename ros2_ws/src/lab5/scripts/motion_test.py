#!/usr/bin/env python3

from math import isclose
from time import monotonic

import rclpy
from geometry_msgs.msg import Twist
from nav_msgs.msg import Odometry
from rclpy.duration import Duration
from rclpy.node import Node
from rclpy.time import Time


class MotionTest(Node):
    def __init__(self):
        super().__init__('motion_test')
        self.odometry = None
        self.command = self.create_publisher(Twist, '/cmd_vel', 10)
        self.create_subscription(Odometry, '/odom', self.on_odometry, 1)

    def on_odometry(self, message):
        self.odometry = message

    def run(self):
        wall_deadline = monotonic() + 25.0
        while self.odometry is None or self.command.get_subscription_count() == 0:
            if monotonic() >= wall_deadline:
                raise TimeoutError('Timed out waiting for /odom data and a /cmd_vel subscriber')
            rclpy.spin_once(self, timeout_sec=0.1)

        initial_x = self.odometry.pose.pose.position.x
        simulation_end = Time.from_msg(self.odometry.header.stamp) + Duration(seconds=3)
        forward = Twist()
        forward.linear.x = 0.2

        wall_deadline = monotonic() + 25.0
        try:
            while Time.from_msg(self.odometry.header.stamp) < simulation_end:
                if monotonic() >= wall_deadline:
                    raise TimeoutError('Odometry did not advance by 3 seconds of simulation time')
                self.command.publish(forward)
                rclpy.spin_once(self, timeout_sec=0.1)
        finally:
            if self.context.ok():
                self.command.publish(Twist())

        final_x = self.odometry.pose.pose.position.x
        distance = final_x - initial_x
        measurement = f'X: {initial_x:.4f} -> {final_x:.4f} m, delta X = {distance:.4f} m'
        if not isclose(distance, 0.60, rel_tol=0.0, abs_tol=0.05):
            raise AssertionError(f'{measurement}; expected 0.60 +/- 0.05 m')
        self.get_logger().info(measurement)


def main():
    with rclpy.init(), MotionTest() as node:
        try:
            node.run()
        except (AssertionError, TimeoutError) as error:
            node.get_logger().error(str(error))
            return 1
    return 0


if __name__ == '__main__':
    raise SystemExit(main())
