cmake_minimum_required(VERSION 3.16)
project(lab5 LANGUAGES NONE)

find_package(ament_cmake REQUIRED)

install(FILES config/bridge.yaml DESTINATION share/${PROJECT_NAME}/config)
install(FILES launch/simulation.launch.py DESTINATION share/${PROJECT_NAME}/launch)
install(PROGRAMS scripts/motion_test.py DESTINATION lib/${PROJECT_NAME} RENAME motion_test)

if(BUILD_TESTING)
  find_package(ament_cmake_ros REQUIRED)
  find_package(launch_testing_ament_cmake REQUIRED)
  add_launch_test(test/test_motion.py TARGET motion_headless TIMEOUT 75
    RUNNER "${ament_cmake_ros_DIR}/run_test_isolated.py")
endif()

ament_package()
