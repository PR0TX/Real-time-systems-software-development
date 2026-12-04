FROM ros:lyrical-ros-base

SHELL ["/bin/bash", "-c"]
WORKDIR /opt/lab4
RUN mkdir /tmp/lab4-apt \
    && sed 's/^Components:.*/Components: main/' /etc/apt/sources.list.d/ubuntu.sources \
        > /tmp/lab4-apt/ubuntu.sources \
    && ln -s /etc/apt/sources.list.d/ros2.sources /tmp/lab4-apt/ros2.sources \
    && apt-get update -o Dir::Etc::sourceparts=/tmp/lab4-apt \
    && DEBIAN_FRONTEND=noninteractive apt-get install -y --no-install-recommends \
        libboost-dev ros-lyrical-rtest \
    && rm -rf /tmp/lab4-apt /var/lib/apt/lists/*

COPY build.sh .
COPY ros2_ws/src ros2_ws/src
ENV LAB4_BUILD_ROOT=/opt/lab4-build

CMD ["bash", "build.sh", "test"]
