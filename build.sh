#!/usr/bin/env bash
set -e

if [[ $# -gt 1 || ( $# -eq 1 && $1 != test ) ]]; then
  echo "Usage: bash build.sh [test]" >&2
  exit 2
fi

lab_dir="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)"
build_root="${LAB5_BUILD_ROOT:-$HOME/ros2_lab5_colcon}"
source /opt/ros/lyrical/setup.bash

mkdir -p -- "$build_root"
cd -- "$build_root"
export ROS_LOG_DIR="${ROS_LOG_DIR:-$PWD/log/ros}"

package_args=(--paths "$lab_dir/ros2_ws/src/lab5")
colcon build "${package_args[@]}" --cmake-args -DBUILD_TESTING=ON

if [[ ${1:-} == test ]]; then
  colcon test "${package_args[@]}" \
    --event-handlers console_direct+ --return-code-on-test-failure
fi
