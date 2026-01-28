#include <rclcpp/rclcpp.hpp>
#include <std_msgs/msg/bool.hpp>
#include <std_msgs/msg/string.hpp>

enum class RobotState
{
  IDLE,
  MOVE,
  AVOID
};

class FSMNode : public rclcpp::Node
{
public:
  FSMNode() : Node("fsm_node"), state_(RobotState::IDLE)
  {
    sub_ = this->create_subscription<std_msgs::msg::Bool>(
      "/obstacle_detected",
      10,
      std::bind(&FSMNode::eventCallback, this, std::placeholders::_1)
    );

    pub_ = this->create_publisher<std_msgs::msg::String>(
      "/robot_state", 10
    );

    publishState();
    RCLCPP_INFO(this->get_logger(), "FSM node started");
  }

private:
  void eventCallback(const std_msgs::msg::Bool::SharedPtr msg)
  {
    switch (state_)
    {
      case RobotState::IDLE:
        state_ = RobotState::MOVE;
        break;

      case RobotState::MOVE:
        if (msg->data)
          state_ = RobotState::AVOID;
        break;

      case RobotState::AVOID:
        if (!msg->data)
          state_ = RobotState::MOVE;
        break;
    }

    publishState();
  }

  void publishState()
  {
    std_msgs::msg::String msg;

    switch (state_)
    {
      case RobotState::IDLE:  msg.data = "IDLE";  break;
      case RobotState::MOVE:  msg.data = "MOVE";  break;
      case RobotState::AVOID: msg.data = "AVOID"; break;
    }

    pub_->publish(msg);

    RCLCPP_INFO_THROTTLE(
      this->get_logger(), *this->get_clock(), 500,
      "FSM state: %s", msg.data.c_str());
  }

  RobotState state_;
  rclcpp::Subscription<std_msgs::msg::Bool>::SharedPtr sub_;
  rclcpp::Publisher<std_msgs::msg::String>::SharedPtr pub_;
};

int main(int argc, char **argv)
{
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<FSMNode>());
  rclcpp::shutdown();
  return 0;
}

