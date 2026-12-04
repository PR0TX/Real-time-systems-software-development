#include "low_pass_filter.hpp"

#include <chrono>
#include <future>
#include <limits>
#include <string>
#include <thread>
#include <unistd.h>

#include <gtest/gtest.h>

namespace
{
using lab4::LowPassFilter;
using lab4::LowPassFilterNode;
using namespace std::chrono_literals;

TEST(LowPassFilter, PreservesConstantSignal)
{
  LowPassFilter filter;
  EXPECT_EQ(filter.apply({4.0, 4.0, 4.0}), (std::vector<double>{4.0, 4.0, 4.0}));
}

TEST(LowPassFilter, SmoothsOscillationsAcrossBatches)
{
  LowPassFilter filter;
  EXPECT_EQ(filter.apply({0.0, 8.0}), (std::vector<double>{0.0, 2.0}));
  EXPECT_EQ(filter.apply({-8.0, 8.0}), (std::vector<double>{-0.5, 1.625}));
}

TEST(LowPassFilterDeathTest, RejectsEmptyBatch)
{
  EXPECT_DEATH(LowPassFilter{}.apply({}), "low-pass filter: empty input");
}

TEST(LowPassFilterDeathTest, RejectsNaNSample)
{
  const double nan = std::numeric_limits<double>::quiet_NaN();
  EXPECT_DEATH((LowPassFilter{}.apply({1.0, nan})), "low-pass filter: non-finite sample");
}

class LowPassFilterNodeTest : public testing::Test
{
protected:
  using Signal = LowPassFilterNode::Signal;

  void SetUp() override
  {
    rclcpp::init(0, nullptr);
    const std::string test_namespace = "/lab4_filter_test_" + std::to_string(getpid());
    auto options = rclcpp::NodeOptions().arguments({"--ros-args", "-r", "__ns:=" + test_namespace});
    filter_ = std::make_shared<LowPassFilterNode>(options);
    peer_ = std::make_shared<rclcpp::Node>("test_peer", test_namespace);
    input_ = peer_->create_publisher<Signal>("joint_signal", 10);
    output_ = peer_->create_subscription<Signal>("filtered_joint_signal", 10,
      [this](const Signal & message) { received_.set_value(message); });
  }

  void TearDown() override
  {
    output_.reset();
    input_.reset();
    peer_.reset();
    filter_.reset();
    rclcpp::shutdown();
  }

  std::promise<Signal> received_;
  std::shared_ptr<LowPassFilterNode> filter_;
  rclcpp::Node::SharedPtr peer_;
  rclcpp::Publisher<Signal>::SharedPtr input_;
  rclcpp::Subscription<Signal>::SharedPtr output_;
};

TEST_F(LowPassFilterNodeTest, PublishesFilteredSignal)
{
  const auto deadline = std::chrono::steady_clock::now() + 5s;
  while (input_->get_subscription_count() == 0 || output_->get_publisher_count() == 0) {
    ASSERT_LT(std::chrono::steady_clock::now(), deadline) << "ROS topics did not match";
    std::this_thread::sleep_for(10ms);
  }

  Signal input;
  input.data = {0.0, 8.0, -8.0};
  auto result = received_.get_future();
  input_->publish(input);

  rclcpp::executors::SingleThreadedExecutor executor;
  executor.add_node(filter_);
  executor.add_node(peer_);
  ASSERT_EQ(executor.spin_until_future_complete(result, 5s), rclcpp::FutureReturnCode::SUCCESS);
  EXPECT_EQ(result.get().data, (std::vector<double>{0.0, 2.0, -0.5}));
}
}  // namespace
