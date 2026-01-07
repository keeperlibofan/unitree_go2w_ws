#include <cstdio>
#include "rclcpp/rclcpp.hpp"
#include "nav_msgs/msg/odometry.hpp"
#include "unitree_go/msg/sport_mode_state.hpp"
#include <unitree/robot/go2/sport/sport_client.hpp>

using namespace std::placeholders;

class DriverNode : public rclcpp::Node
{
public:
  DriverNode() : Node("go2w_driver_node") {
    RCLCPP_INFO(this->get_logger(), "Driver node has been started.");
    odom_pub_ = this->create_publisher<nav_msgs::msg::Odometry>("odom", 10);
    sport_mode_state_sub_ = this->create_subscription<unitree_go::msg::SportModeState>(
      "/lf/sportmodestate", 10,
      std::bind(&DriverNode::sportModeStateCallback, this, std::placeholders::_1));
  }

  void sportModeStateCallback(const unitree_go::msg::SportModeState::SharedPtr msg) {
    nav_msgs::msg::Odometry odom_msg;
    odom_msg.header.stamp.sec = msg->stamp.sec;
    odom_msg.header.stamp.nanosec = msg->stamp.nanosec;
    odom_msg.header.frame_id = "odom"; // 后续改成动态可调整
    odom_msg.child_frame_id = "base"; // 基座框架

    odom_msg.pose.pose.position.x = msg->position[0];
    odom_msg.pose.pose.position.y = msg->position[1];
    odom_msg.pose.pose.position.z = msg->position[2];

    odom_msg.pose.pose.orientation.x = msg->imu_state.quaternion[0];
    odom_msg.pose.pose.orientation.y = msg->imu_state.quaternion[1];
    odom_msg.pose.pose.orientation.z = msg->imu_state.quaternion[2];
    odom_msg.pose.pose.orientation.w = msg->imu_state.quaternion[3];
    
    odom_msg.twist.twist.linear.x = msg->velocity[0];
    odom_msg.twist.twist.linear.y = msg->velocity[1];
    odom_msg.twist.twist.linear.z = msg->velocity[2];
    odom_msg.twist.twist.angular.z = msg->yaw_speed;

    odom_pub_->publish(odom_msg);

    RCLCPP_INFO(this->get_logger(), "Received sport mode state");
  }

private:
  rclcpp::Subscription<unitree_go::msg::SportModeState>::SharedPtr sport_mode_state_sub_;

  // 发布里程计消息的发布者
  rclcpp::Publisher<nav_msgs::msg::Odometry>::SharedPtr odom_pub_;
};


int main(int argc, char ** argv)
{
  rclcpp::init(argc, argv);
  auto node = std::make_shared<DriverNode>();
  rclcpp::spin(node);
  rclcpp::shutdown();
  return 0;
}
