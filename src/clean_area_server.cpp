#include <rclcpp/rclcpp.hpp>
#include <std_msgs/msg/string.hpp>

using namespace std::chrono_literals;

class CleanAreaServer : public rclcpp::Node
{
public:
  CleanAreaServer() : Node("clean_area_server")
  {
    goal_sub_ = this->create_subscription<std_msgs::msg::String>(
      "/clean_area/goal", 10,
      std::bind(&CleanAreaServer::goal_callback, this, std::placeholders::_1));

    feedback_pub_ = this->create_publisher<std_msgs::msg::String>(
      "/clean_area/feedback", 10);

    result_pub_ = this->create_publisher<std_msgs::msg::String>(
      "/clean_area/result", 10);

    RCLCPP_INFO(this->get_logger(), "Clean Area Server started.");
  }

private:
  void goal_callback(const std_msgs::msg::String::SharedPtr msg)
  {
    RCLCPP_INFO(this->get_logger(), "Received goal: %s", msg->data.c_str());

    // 模拟执行过程
    for (int progress = 0; progress <= 100; progress += 20)
    {
      auto feedback = std_msgs::msg::String();
      feedback.data = "Progress: " + std::to_string(progress) + "%";
      feedback_pub_->publish(feedback);

      RCLCPP_INFO(this->get_logger(), "Feedback sent: %s", feedback.data.c_str());
      rclcpp::sleep_for(1s);
    }

    auto result = std_msgs::msg::String();
    result.data = "Clean Area finished successfully.";
    result_pub_->publish(result);

    RCLCPP_INFO(this->get_logger(), "Result sent.");
  }

  rclcpp::Subscription<std_msgs::msg::String>::SharedPtr goal_sub_;
  rclcpp::Publisher<std_msgs::msg::String>::SharedPtr feedback_pub_;
  rclcpp::Publisher<std_msgs::msg::String>::SharedPtr result_pub_;
};

int main(int argc, char **argv)
{
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<CleanAreaServer>());
  rclcpp::shutdown();
  return 0;
}

