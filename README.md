# Лабораторна робота №4 · ROS 2 Lyrical

## Збірка й тести

```bash
sudo apt install build-essential cmake libboost-dev python3-colcon-common-extensions \
  ros-lyrical-ament-cmake-gtest ros-lyrical-ament-cmake-gmock \
  ros-lyrical-rtest ros-lyrical-std-msgs ros-lyrical-std-srvs
bash build.sh test
```

## Вузли

```bash
source ~/ros2_lab4_colcon/install/setup.bash
ros2 run lab4 low_pass_filter
ros2 run lab4 battery_monitor
```

## Docker

```bash
docker build -t ros2-lab4 .
docker run --rm ros2-lab4
```
