import rclpy
from rclpy.node import Node
from unitree_api.msg import Request

class HelloWorldNode(Node):
    def __init__(self):
        super().__init__('helloworld_py')
        self.pub = self.create_publisher(Request, "/api/sport/request", 10)

        self.timer = self.create_timer(1.0, self.on_timer)

    def on_timer(self):
        msg = Request()
        msg.header.identity.api_id = 1016
        self.pub.publish(msg)

def main():
    rclpy.init()
    node = HelloWorldNode()
    rclpy.spin(node)
    rclpy.shutdown()

if __name__ == '__main__':
    main()