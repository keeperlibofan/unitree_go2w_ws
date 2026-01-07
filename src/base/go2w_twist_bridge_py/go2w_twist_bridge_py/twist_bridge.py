import rclpy
import json
from geometry_msgs.msg import Twist
from unitree_api.msg import Request
from .sport_model import (
    ROBOT_SPORT_API_ID_BALANCESTAND,
    ROBOT_SPORT_API_ID_MOVE
)


class TwistBridge:
    def __init__(self):
        rclpy.init()
        self.node = rclpy.create_node('twist_bridge_py')
        self.node.get_logger().info('Twist bridge Python node started')
        
        # Create publisher for API requests
        self.twist_pub = self.node.create_publisher(Request, '/api/sport/request', 10)
        
        # Create subscription for velocity commands
        self.twist_sub = self.node.create_subscription(
            Twist,
            '/cmd_vel',
            self.twist_callback,
            10
        )

    def twist_callback(self, twist: Twist):
        """Convert Twist command to API Request"""
        request_msg = Request()
        
        # Extract linear and angular velocities
        x = twist.linear.x
        y = twist.linear.y
        z = twist.angular.z
        
        # Determine API ID
        api_id = ROBOT_SPORT_API_ID_BALANCESTAND
        
        if x != 0.0 or y != 0.0 or z != 0.0:
            api_id = ROBOT_SPORT_API_ID_MOVE
            # Create JSON parameter
            param_dict = {
                "x": float(x),
                "y": float(y),
                "z": float(z)
            }
            request_msg.parameter = json.dumps(param_dict)
        
        # Set API ID in request
        request_msg.header.identity.api_id = api_id
        
        # Publish the request
        self.twist_pub.publish(request_msg)

    def run(self):
        rclpy.spin(self.node)

    def destroy(self):
        self.node.destroy_node()
        rclpy.shutdown()


def main(args=None):
    bridge = TwistBridge()
    try:
        bridge.run()
    except KeyboardInterrupt:
        pass
    finally:
        bridge.destroy()


if __name__ == '__main__':
    main()
