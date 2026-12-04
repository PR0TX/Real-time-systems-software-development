cmake_minimum_required(VERSION 3.16)
project(lab4 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(std_msgs REQUIRED)
find_package(std_srvs REQUIRED)

set(message_support std_msgs::std_msgs__rosidl_typesupport_cpp)
set(service_support std_srvs::std_srvs__rosidl_typesupport_cpp)

add_executable(low_pass_filter src/low_pass_filter_main.cpp)
target_link_libraries(low_pass_filter PRIVATE rclcpp::rclcpp ${message_support})

add_executable(battery_monitor src/battery_monitor_main.cpp src/battery_monitor.cpp)
target_link_libraries(battery_monitor PRIVATE rclcpp::rclcpp ${message_support} ${service_support})

install(TARGETS low_pass_filter battery_monitor DESTINATION lib/${PROJECT_NAME})

if(BUILD_TESTING)
  find_package(ament_cmake_gtest REQUIRED)
  find_package(ament_cmake_gmock REQUIRED)
  find_package(rtest REQUIRED)

  ament_add_gtest(test_low_pass_filter test/test_low_pass_filter.cpp
    ENV GTEST_DEATH_TEST_STYLE=threadsafe TIMEOUT 20)
  target_include_directories(test_low_pass_filter PRIVATE src)
  target_link_libraries(test_low_pass_filter rclcpp::rclcpp ${message_support})

  ament_add_gmock(test_battery_monitor test/test_battery_monitor.cpp src/battery_monitor.cpp
    SKIP_LINKING_MAIN_LIBRARIES TIMEOUT 20)

  set_property(TARGET test_battery_monitor PROPERTY LINK_LIBRARIES "")
  target_include_directories(test_battery_monitor PRIVATE src)
  target_link_libraries(test_battery_monitor rclcpp::rclcpp ${message_support} ${service_support}
    rtest::publisher_mock rtest::subscription_mock rtest::timer_mock rtest::service_mock)
endif()

ament_package()
