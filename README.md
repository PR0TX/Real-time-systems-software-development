# Лабораторна робота №5 · ROS 2 Lyrical і Gazebo Sim

## Збірка та тест без графічного вікна

```bash
sudo apt install cmake python3-colcon-common-extensions \
  ros-lyrical-ament-cmake-ros ros-lyrical-launch-testing-ament-cmake \
  ros-lyrical-ros-gz-bridge ros-lyrical-ros-gz-sim ros-lyrical-turtlebot3-gazebo
bash build.sh test
```

## Ручний запуск

- У першому терміналі `source ~/ros2_lab5_colcon/install/setup.bash` і `ros2 launch lab5 simulation.launch.py`. Для графічного вікна `gui:=true`.
- У другому терміналі той самий `source`. Перевірка теми через `ros2 topic list` і `ros2 topic echo /odom --once`, потім `ros2 run lab5 motion_test`.

## Docker

```bash
docker build -t ros2-lab5 .
docker run --rm ros2-lab5
```
