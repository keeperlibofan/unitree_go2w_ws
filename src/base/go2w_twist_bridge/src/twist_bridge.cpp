#include <rclcpp/rclcpp.hpp>
#include <geometry_msgs/msg/twist.hpp>
#include <unitree_api/msg/request.hpp>
#include "sport_model.hpp"
#include "nlohmann/json.hpp"


using namespace std::placeholders;
using namespace unitree::robot::go2;
/*

 */
class TwistBridge : public rclcpp::Node {
public:
    TwistBridge() : Node("twist_bridge") {
        RCLCPP_INFO(this->get_logger(), "Twist bridge node started");
        twist_pub_ = this->create_publisher<unitree_api::msg::Request>("/api/sport/request", 10);
        twist_sub_ = this->create_subscription<geometry_msgs::msg::Twist>(
            "/cmd_vel", 10,
            std::bind(&TwistBridge::twistCallback, this, std::placeholders::_1)
        );
    }
private:
    rclcpp::Publisher<unitree_api::msg::Request>::SharedPtr twist_pub_;
    rclcpp::Subscription<geometry_msgs::msg::Twist>::SharedPtr twist_sub_;
    
    void twistCallback(const geometry_msgs::msg::Twist& twist) {
        unitree_api::msg::Request request_msg;

        // 转换实现
        double x = twist.linear.x;
        double y = twist.linear.y;
        double z = twist.angular.z;

        auto api_id = ROBOT_SPORT_API_ID_BALANCESTAND;
        if (x != 0.0 || y != 0.0 || z != 0.0) {
            api_id = ROBOT_SPORT_API_ID_MOVE;
            nlohmann::json j;
            j["x"] = x;
            j["y"] = y;
            j["z"] = z;
            request_msg.header.identity.api_id = api_id;
            request_msg.parameter = j.dump();
        }

        twist_pub_->publish(request_msg);
    }
};

int main(int argc, char *argv[]) {
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<TwistBridge>());
    rclcpp::shutdown();
    return 0;
}
