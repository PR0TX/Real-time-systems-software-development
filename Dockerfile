FROM ros:lyrical

<<<<<<< Updated upstream
SHELL ["/bin/bash", "-c"]

ENV DEBIAN_FRONTEND=noninteractive
WORKDIR /ros2_ws

COPY ros2_ws/src /ros2_ws/src

RUN apt-get update \
    && rosdep update \
    && rosdep install --from-paths src --ignore-src -r -y \
    && rm -rf /var/lib/apt/lists/*

RUN source /opt/ros/${ROS_DISTRO}/setup.bash \
    && colcon build --symlink-install

COPY entrypoint.sh /entrypoint.sh
RUN chmod +x /entrypoint.sh

ENTRYPOINT ["/entrypoint.sh"]
CMD ["bash"]
=======
WORKDIR /opt/lab5
RUN apt-get update \
    && apt-get install -y --no-install-recommends \
        ros-lyrical-launch-testing-ament-cmake \
        ros-lyrical-ros-gz-bridge \
        ros-lyrical-ros-gz-sim \
        ros-lyrical-turtlebot3-gazebo \
    && rm -rf /var/lib/apt/lists/*

COPY build.sh .
COPY ros2_ws/src ros2_ws/src
ENV LAB5_BUILD_ROOT=/opt/lab5-build
>>>>>>> Stashed changes

