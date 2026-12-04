#pragma once

#include <chrono>
#include <string>

#include <rclcpp/rclcpp.hpp>
#include <std_msgs/msg/bool.hpp>
#include <std_msgs/msg/float32.hpp>
#include <std_srvs/srv/trigger.hpp>

namespace lab4
{
enum LedColor {GREEN = 1, RED = 2};

class HardwareLogger
{
public:
  virtual ~HardwareLogger() = default;
  virtual void logCriticalFault(const std::string & reason, float voltage) = 0;
  virtual void setStatusLed(int color_code) = 0;
};

class BatteryMonitor : public rclcpp::Node
{
public:
  explicit BatteryMonitor(
    HardwareLogger & hardware, const rclcpp::NodeOptions & options = rclcpp::NodeOptions());

private:
  using Voltage = std_msgs::msg::Float32;
  using EmergencyStop = std_msgs::msg::Bool;
  using ResetFault = std_srvs::srv::Trigger;

  void on_voltage(float voltage);
  bool voltage_timed_out() const;
  void reset_fault(ResetFault::Response & response);
  void enter_fault(const std::string & reason, float voltage);
  void signal_stop(bool stop);

  static constexpr float minimum_voltage_ = 10.5F;
  static constexpr auto watchdog_period_ = std::chrono::seconds{1};
  static constexpr auto sensor_timeout_ = std::chrono::seconds{3};

  HardwareLogger & hardware_;
  rclcpp::Time last_reading_time_;
  bool last_reading_is_normal_ = false;
  bool fault_ = false;
  rclcpp::Publisher<EmergencyStop>::SharedPtr emergency_stop_;
  rclcpp::Subscription<Voltage>::SharedPtr voltage_input_;
  rclcpp::Service<ResetFault>::SharedPtr reset_service_;
  rclcpp::TimerBase::SharedPtr watchdog_;
};
}  // namespace lab4
