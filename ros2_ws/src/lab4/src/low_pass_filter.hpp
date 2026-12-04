#pragma once

#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <optional>
#include <vector>

#include <rclcpp/rclcpp.hpp>
#include <std_msgs/msg/float64_multi_array.hpp>

namespace lab4
{
class LowPassFilter
{
public:
  std::vector<double> apply(const std::vector<double> & samples)
  {
    if (samples.empty()) {
      std::fputs("low-pass filter: empty input\n", stderr);
      std::abort();
    }
    std::vector<double> filtered;
    filtered.reserve(samples.size());
    for (const double sample : samples) {
      if (!std::isfinite(sample)) {
        std::fputs("low-pass filter: non-finite sample\n", stderr);
        std::abort();
      }
      previous_ = std::lerp(previous_.value_or(sample), sample, alpha_);
      filtered.push_back(*previous_);
    }
    return filtered;
  }

private:
  static constexpr double alpha_ = 0.25;
  std::optional<double> previous_;
};

class LowPassFilterNode : public rclcpp::Node
{
public:
  using Signal = std_msgs::msg::Float64MultiArray;

  explicit LowPassFilterNode(const rclcpp::NodeOptions & options = rclcpp::NodeOptions())
  : Node("low_pass_filter", options)
  {
    output_ = create_publisher<Signal>("filtered_joint_signal", 10);
    input_ = create_subscription<Signal>("joint_signal", 10, [this](const Signal & batch) {
      Signal filtered;
      filtered.layout = batch.layout;
      filtered.data = filter_.apply(batch.data);
      output_->publish(filtered);
    });
  }

private:
  LowPassFilter filter_;
  rclcpp::Publisher<Signal>::SharedPtr output_;
  rclcpp::Subscription<Signal>::SharedPtr input_;
};
}  // namespace lab4
