#include "battery_monitor.hpp"

#include <unistd.h>

#include <gmock/gmock.h>
#include <rtest/create_timer_mock.hpp>
#include <rtest/publisher_mock.hpp>
#include <rtest/service_mock.hpp>
#include <rtest/subscription_mock.hpp>
#include <rtest/test_clock.hpp>

namespace
{
using lab4::BatteryMonitor;
using lab4::GREEN;
using lab4::RED;
using testing::_;
using testing::Field;
using testing::Mock;
using testing::StrictMock;
using namespace std::chrono_literals;

using Voltage = std_msgs::msg::Float32;
using EmergencyStop = std_msgs::msg::Bool;
using ResetFault = std_srvs::srv::Trigger;

class MockHardwareLogger : public lab4::HardwareLogger
{
public:
  MOCK_METHOD(void, logCriticalFault, (const std::string & reason, float voltage), (override));
  MOCK_METHOD(void, setStatusLed, (int color_code), (override));
};

class BatteryMonitorTest : public testing::Test
{
protected:
  void SetUp() override
  {
    const std::string test_namespace = "/lab4_battery_test_" + std::to_string(getpid()) +
      "/" + testing::UnitTest::GetInstance()->current_test_info()->name();
    auto options = rclcpp::NodeOptions()
      .arguments({"--ros-args", "-r", "__ns:=" + test_namespace})
      .parameter_overrides({rclcpp::Parameter("use_sim_time", true)})
      .use_clock_thread(false);
    monitor_ = std::make_shared<BatteryMonitor>(hardware_, options);
    voltage_ = rtest::findSubscription<Voltage>(monitor_, test_namespace + "/battery_voltage");
    stop_ = rtest::findPublisher<EmergencyStop>(monitor_, test_namespace + "/emergency_stop");
    ASSERT_TRUE(voltage_);
    ASSERT_TRUE(stop_);
  }

  void send_voltage(float voltage)
  {
    Voltage message;
    message.data = voltage;
    voltage_->handle_message(message);
  }

  StrictMock<MockHardwareLogger> hardware_;
  std::shared_ptr<BatteryMonitor> monitor_;
  rclcpp::Subscription<Voltage>::SharedPtr voltage_;
  std::shared_ptr<rtest::PublisherMock<EmergencyStop>> stop_;
};

TEST_F(BatteryMonitorTest, NormalVoltageSetsGreenLedAndClearsEmergencyStop)
{
  EXPECT_CALL(hardware_, setStatusLed(GREEN));
  EXPECT_CALL(*stop_, publish(Field(&EmergencyStop::data, false)));

  send_voltage(12.4F);
}

TEST_F(BatteryMonitorTest, UnderVoltageLogsOneFaultAndPublishesEmergencyStop)
{
  EXPECT_CALL(hardware_, logCriticalFault("UNDER_VOLTAGE", 9.8F)).Times(1);
  EXPECT_CALL(hardware_, setStatusLed(RED));
  EXPECT_CALL(*stop_, publish(Field(&EmergencyStop::data, true)));

  send_voltage(9.8F);
  send_voltage(9.8F);
}

TEST_F(BatteryMonitorTest, WatchdogDetectsMissingVoltage)
{
  const auto timers = rtest::findTimers(monitor_);
  ASSERT_EQ(timers.size(), 1U);
  int64_t period_ns = 0;
  ASSERT_EQ(rcl_timer_get_period(timers.front()->get_timer_handle().get(), &period_ns), RCL_RET_OK);
  EXPECT_EQ(std::chrono::nanoseconds{period_ns}, 1s);

  rtest::TriggeringTestClock clock(monitor_);
  EXPECT_CALL(*stop_, publish(_)).Times(0);
  clock.advance(2s);
  ASSERT_TRUE(Mock::VerifyAndClearExpectations(stop_.get()));

  EXPECT_CALL(hardware_, logCriticalFault("SENSOR_TIMEOUT", 0.0F));
  EXPECT_CALL(hardware_, setStatusLed(RED));
  EXPECT_CALL(*stop_, publish(Field(&EmergencyStop::data, true)));
  clock.advance(1s);
}

TEST_F(BatteryMonitorTest, ResetFaultSucceedsAfterNormalVoltage)
{
  const auto reset = rtest::findService<ResetFault>(monitor_, "/reset_fault");
  ASSERT_TRUE(reset);
  const auto request_header = std::make_shared<rmw_request_id_t>();
  const auto request = std::make_shared<ResetFault::Request>();

  EXPECT_CALL(hardware_, logCriticalFault("UNDER_VOLTAGE", 9.8F));
  EXPECT_CALL(hardware_, setStatusLed(RED));
  EXPECT_CALL(*stop_, publish(Field(&EmergencyStop::data, true)));
  send_voltage(9.8F);

  EXPECT_CALL(*reset, send_response(_, Field(&ResetFault::Response::success, false)));
  reset->handle_request(request_header, request);

  send_voltage(12.0F);
  EXPECT_CALL(hardware_, setStatusLed(GREEN));
  EXPECT_CALL(*stop_, publish(Field(&EmergencyStop::data, false)));
  EXPECT_CALL(*reset, send_response(_, Field(&ResetFault::Response::success, true)));
  reset->handle_request(request_header, request);
}
}  // namespace

int main(int argc, char ** argv)
{
  testing::InitGoogleMock(&argc, argv);
  rclcpp::init(argc, argv);
  const int result = RUN_ALL_TESTS();
  rclcpp::shutdown();
  return result;
}
