#include <rclcpp/rclcpp.hpp>
#include <rclcpp/qos.hpp>
#include <sensor_msgs/msg/image.hpp>
#include <std_msgs/msg/bool.hpp>

#include "depth_cuda.cuh"

class PerceptionCudaNode : public rclcpp::Node
{
public:
  PerceptionCudaNode() : Node("perception_cuda_node")
  {
    auto qos = rclcpp::SensorDataQoS();

    sub_ = this->create_subscription<sensor_msgs::msg::Image>(
      "/ascamera_hp60c/camera_publisher/depth0/image_raw",
      qos,
      std::bind(&PerceptionCudaNode::depthCallback, this, std::placeholders::_1)
    );

    pub_ = this->create_publisher<std_msgs::msg::Bool>(
      "/obstacle_detected", 10
    );

    RCLCPP_INFO(this->get_logger(), "Perception CUDA node started");
  }

private:
  void depthCallback(const sensor_msgs::msg::Image::SharedPtr msg)
  {
    const uint16_t* depth_cpu =
        reinterpret_cast<const uint16_t*>(msg->data.data());

    int size = msg->height * msg->width;

    float min_depth_m = 0.0f;
    computeMinDepthCUDA(depth_cpu, size, &min_depth_m);

    std_msgs::msg::Bool event;
    event.data = (min_depth_m < 0.6f);

    pub_->publish(event);

    RCLCPP_INFO_THROTTLE(
      this->get_logger(), *this->get_clock(), 1000,
      "Min depth: %.2f m -> obstacle: %s",
      min_depth_m, event.data ? "YES" : "NO");
  }

  rclcpp::Subscription<sensor_msgs::msg::Image>::SharedPtr sub_;
  rclcpp::Publisher<std_msgs::msg::Bool>::SharedPtr pub_;
};

int main(int argc, char **argv)
{
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<PerceptionCudaNode>());
  rclcpp::shutdown();
  return 0;
}

