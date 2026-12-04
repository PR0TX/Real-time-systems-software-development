#!/usr/bin/env bash
set -e

if [[ $# -gt 1 || ( $# -eq 1 && $1 != test ) ]]; then
  echo "Usage: bash build.sh [test]" >&2
  exit 2
fi

lab_dir="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)"
build_root="${LAB4_BUILD_ROOT:-$HOME/ros2_lab4_colcon}"
source /opt/ros/lyrical/setup.bash

mkdir -p -- "$build_root"
cd -- "$build_root"
export CMAKE_BUILD_PARALLEL_LEVEL="${CMAKE_BUILD_PARALLEL_LEVEL:-2}"

package_args=(--base-paths "$lab_dir/ros2_ws/src" --packages-select lab4)
colcon build "${package_args[@]}" \
  --cmake-args -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=ON -DCMAKE_EXPORT_COMPILE_COMMANDS=ON

if [[ ${1:-} == test ]]; then
  colcon test "${package_args[@]}" \
    --event-handlers console_direct+ --return-code-on-test-failure
fi
