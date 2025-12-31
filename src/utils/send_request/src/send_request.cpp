/*
    发送Unitree API请求
    功能：发送api_id为1006的GetSportLease请求
*/
#include "rclcpp/rclcpp.hpp"
#include "unitree_api/msg/request.hpp"

using namespace std::chrono_literals;

class SendRequestNode : public rclcpp::Node {
public:
    SendRequestNode() : Node("send_request_node") {
        RCLCPP_INFO(this->get_logger(), "SendRequest节点已创建！");
        
        // 创建发布者
        pub_ = this->create_publisher<unitree_api::msg::Request>("/api/sport/request", 10);
        
        // 创建定时器，每秒发送一次请求
        timer_ = this->create_wall_timer(
            1000ms,
            std::bind(&SendRequestNode::send_request, this)
        );
    }

private:
    rclcpp::Publisher<unitree_api::msg::Request>::SharedPtr pub_;
    rclcpp::TimerBase::SharedPtr timer_;
    
    void send_request() {
        unitree_api::msg::Request request;
        
        // 设置唯一ID（使用时间戳）
        auto now = std::chrono::system_clock::now();
        auto timestamp = std::chrono::duration_cast<std::chrono::milliseconds>(
            now.time_since_epoch()).count();
        request.header.identity.id = timestamp;
        
        // 设置API ID
        request.header.identity.api_id = 1006;  // GetSportLease
        
        // 发布
        pub_->publish(request);
        RCLCPP_INFO(this->get_logger(), "发送请求 ID: %ld", timestamp);
    }
    
};

int main(int argc, char * argv[]) {
    // 初始化ROS2
    rclcpp::init(argc, argv);
    
    // 创建节点并运行
    rclcpp::spin(std::make_shared<SendRequestNode>());
    
    // 释放资源
    rclcpp::shutdown();
    return 0;
}
