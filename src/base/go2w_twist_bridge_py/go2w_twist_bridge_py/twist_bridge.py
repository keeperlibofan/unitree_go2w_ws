import rclpy
from geometry_msgs.msg import Twist

class TwistBridge:
    def __init__(self):
        rclpy.init()
        self.node = rclpy.create_node('twist_bridge_py')
        self.node.get_logger().info('Twist bridge Python node started')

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
