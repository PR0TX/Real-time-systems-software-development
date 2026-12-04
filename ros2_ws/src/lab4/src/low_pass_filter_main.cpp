#include "low_pass_filter.hpp"

int main(int argc, char ** argv)
{
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<lab4::LowPassFilterNode>());
  rclcpp::shutdown();
  return 0;
}
