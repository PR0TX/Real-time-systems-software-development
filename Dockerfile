FROM ros:lyrical-ros-base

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

CMD ["bash", "build.sh", "test"]
