#include "battery_monitor.hpp"

namespace
{
class ConsoleHardwareLogger : public lab4::HardwareLogger
{
public:
  void logCriticalFault(const std::string & reason, float voltage) override
  {
    RCLCPP_ERROR(logger_, "%s (%.2f V)", reason.c_str(), static_cast<double>(voltage));
  }

  void setStatusLed(int color_code) override
  {
    RCLCPP_INFO(logger_, "Status LED %s", color_code == lab4::GREEN ? "GREEN" : "RED");
  }

private:
  rclcpp::Logger logger_ = rclcpp::get_logger("battery_hardware");
};
}  // namespace

int main(int argc, char ** argv)
{
  rclcpp::init(argc, argv);
  ConsoleHardwareLogger hardware;
  rclcpp::spin(std::make_shared<lab4::BatteryMonitor>(hardware));
  rclcpp::shutdown();
  return 0;
}
