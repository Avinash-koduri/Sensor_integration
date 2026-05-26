#include <string>
#include "rclcpp/rclcpp.hpp"
#include "sensor_msgs/msg/image.hpp"

class CameraProcessor : public rclcpp::Node
{
public:
  CameraProcessor()
  : Node("camera_processor")
  {
    camera_topic_ = this->declare_parameter<std::string>("camera.image_topic", "/camera/image_raw");
    processed_topic_ = this->declare_parameter<std::string>("camera.processed_topic", "/camera/processed");

    image_sub_ = this->create_subscription<sensor_msgs::msg::Image>(
      camera_topic_, rclcpp::SensorDataQoS(),
      std::bind(&CameraProcessor::imageCallback, this, std::placeholders::_1));

    image_pub_ = this->create_publisher<sensor_msgs::msg::Image>(processed_topic_, 10);

    RCLCPP_INFO(this->get_logger(), "CameraProcessor ready. Subscribed to '%s' and publishing to '%s'",
                camera_topic_.c_str(), processed_topic_.c_str());
  }

private:
  void imageCallback(const sensor_msgs::msg::Image::SharedPtr msg)
  {
    RCLCPP_INFO(this->get_logger(),
                "Received camera image '%s' %ux%u encoding=%s seq=%u",
                msg->header.frame_id.c_str(), msg->width, msg->height,
                msg->encoding.c_str(), msg->header.stamp.sec);

    image_pub_->publish(*msg);
  }

  std::string camera_topic_;
  std::string processed_topic_;
  rclcpp::Subscription<sensor_msgs::msg::Image>::SharedPtr image_sub_;
  rclcpp::Publisher<sensor_msgs::msg::Image>::SharedPtr image_pub_;
};

int main(int argc, char ** argv)
{
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<CameraProcessor>());
  rclcpp::shutdown();
  return 0;
}
