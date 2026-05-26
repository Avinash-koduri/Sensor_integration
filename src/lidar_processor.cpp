#include <algorithm>
#include <cmath>
#include <limits>
#include <string>
#include "rclcpp/rclcpp.hpp"
#include "sensor_msgs/msg/laser_scan.hpp"

class LidarProcessor : public rclcpp::Node
{
public:
  LidarProcessor()
  : Node("lidar_processor")
  {
    scan_topic_ = this->declare_parameter<std::string>("lidar.scan_topic", "/scan");
    filtered_topic_ = this->declare_parameter<std::string>("lidar.filtered_topic", "/scan/filtered");
    min_valid_range_ = this->declare_parameter<double>("lidar.min_valid_range", 0.05);
    max_valid_range_ = this->declare_parameter<double>("lidar.max_valid_range", 30.0);

    scan_sub_ = this->create_subscription<sensor_msgs::msg::LaserScan>(
      scan_topic_, rclcpp::SensorDataQoS(),
      std::bind(&LidarProcessor::scanCallback, this, std::placeholders::_1));

    scan_pub_ = this->create_publisher<sensor_msgs::msg::LaserScan>(filtered_topic_, 10);

    RCLCPP_INFO(this->get_logger(), "LidarProcessor ready. Subscribed to '%s' and publishing to '%s'",
                scan_topic_.c_str(), filtered_topic_.c_str());
  }

private:
  void scanCallback(const sensor_msgs::msg::LaserScan::SharedPtr msg)
  {
    float min_range = std::numeric_limits<float>::infinity();
    float max_range = -std::numeric_limits<float>::infinity();

    for (auto range : msg->ranges) {
      if (std::isfinite(range)) {
        min_range = std::min(min_range, range);
        max_range = std::max(max_range, range);
      }
    }

    if (!std::isfinite(min_range)) {
      RCLCPP_WARN(this->get_logger(), "Laser scan contained no finite range values.");
    } else {
      RCLCPP_INFO(this->get_logger(), "Laser scan range min=%.3f max=%.3f", min_range, max_range);
    }

    auto filtered_msg = *msg;
    for (auto &range : filtered_msg.ranges) {
      if (!std::isfinite(range) || range < static_cast<float>(min_valid_range_) || range > static_cast<float>(max_valid_range_)) {
        range = std::numeric_limits<float>::infinity();
      }
    }

    scan_pub_->publish(filtered_msg);
  }

  std::string scan_topic_;
  std::string filtered_topic_;
  double min_valid_range_;
  double max_valid_range_;
  rclcpp::Subscription<sensor_msgs::msg::LaserScan>::SharedPtr scan_sub_;
  rclcpp::Publisher<sensor_msgs::msg::LaserScan>::SharedPtr scan_pub_;
};

int main(int argc, char ** argv)
{
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<LidarProcessor>());
  rclcpp::shutdown();
  return 0;
}
