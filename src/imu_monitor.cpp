#include <string>
#include "rclcpp/rclcpp.hpp"
#include "sensor_msgs/msg/imu.hpp"

class ImuMonitor : public rclcpp::Node
{
public:
  ImuMonitor()
  : Node("imu_monitor")
  {
    imu_topic_ = this->declare_parameter<std::string>("imu.imu_topic", "/imu/data");
    processed_topic_ = this->declare_parameter<std::string>("imu.processed_topic", "/imu/processed");

    imu_sub_ = this->create_subscription<sensor_msgs::msg::Imu>(
      imu_topic_, rclcpp::SensorDataQoS(),
      std::bind(&ImuMonitor::imuCallback, this, std::placeholders::_1));

    imu_pub_ = this->create_publisher<sensor_msgs::msg::Imu>(processed_topic_, 10);

    RCLCPP_INFO(this->get_logger(), "ImuMonitor ready. Subscribed to '%s' and publishing to '%s'",
                imu_topic_.c_str(), processed_topic_.c_str());
  }

private:
  void imuCallback(const sensor_msgs::msg::Imu::SharedPtr msg)
  {
    RCLCPP_INFO(this->get_logger(),
                "IMU data frame='%s' orientation=(%.3f, %.3f, %.3f, %.3f) angular_velocity=(%.3f, %.3f, %.3f)",
                msg->header.frame_id.c_str(),
                msg->orientation.x, msg->orientation.y, msg->orientation.z, msg->orientation.w,
                msg->angular_velocity.x, msg->angular_velocity.y, msg->angular_velocity.z);

    imu_pub_->publish(*msg);
  }

  std::string imu_topic_;
  std::string processed_topic_;
  rclcpp::Subscription<sensor_msgs::msg::Imu>::SharedPtr imu_sub_;
  rclcpp::Publisher<sensor_msgs::msg::Imu>::SharedPtr imu_pub_;
};

int main(int argc, char ** argv)
{
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<ImuMonitor>());
  rclcpp::shutdown();
  return 0;
}
