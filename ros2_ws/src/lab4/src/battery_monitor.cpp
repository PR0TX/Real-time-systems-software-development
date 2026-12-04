#include "battery_monitor.hpp"

#include <cmath>

namespace lab4
{
BatteryMonitor::BatteryMonitor(HardwareLogger & hardware, const rclcpp::NodeOptions & options)
: Node("battery_monitor", options), hardware_(hardware), last_reading_time_(now())
{
  emergency_stop_ = create_publisher<EmergencyStop>("emergency_stop", 10);
  voltage_input_ = create_subscription<Voltage>("battery_voltage", 10, [this](const Voltage & msg) {
    on_voltage(msg.data);
  });
  reset_service_ = create_service<ResetFault>("reset_fault", [this](
    ResetFault::Request::SharedPtr, ResetFault::Response::SharedPtr response) {
    reset_fault(*response);
  });
  watchdog_ = create_timer(watchdog_period_, [this]() {
    if (voltage_timed_out()) {
      enter_fault("SENSOR_TIMEOUT", 0.0F);
    }
  });
}

void BatteryMonitor::on_voltage(float voltage)
{
  if (!std::isfinite(voltage)) {
    return;
  }

  last_reading_time_ = now();
  last_reading_is_normal_ = voltage >= minimum_voltage_;
  if (!last_reading_is_normal_) {
    enter_fault("UNDER_VOLTAGE", voltage);
  } else if (!fault_) {
    signal_stop(false);
  }
}

bool BatteryMonitor::voltage_timed_out() const
{
  return (now() - last_reading_time_).to_chrono<std::chrono::nanoseconds>() >= sensor_timeout_;
}

void BatteryMonitor::reset_fault(ResetFault::Response & response)
{
  if (!fault_) {
    response.message = "No fault to reset";
    return;
  }
  if (!last_reading_is_normal_ || voltage_timed_out()) {
    response.message = "A recent normal voltage reading is required";
    return;
  }

  fault_ = false;
  signal_stop(false);
  response.success = true;
  response.message = "Fault reset";
}

void BatteryMonitor::enter_fault(const std::string & reason, float voltage)
{
  if (fault_) {
    return;
  }

  fault_ = true;
  hardware_.logCriticalFault(reason, voltage);
  signal_stop(true);
}

void BatteryMonitor::signal_stop(bool stop)
{
  hardware_.setStatusLed(stop ? RED : GREEN);
  EmergencyStop message;
  message.data = stop;
  emergency_stop_->publish(message);
}
}  // namespace lab4
