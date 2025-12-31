"""
需求：
    编写键盘控制节点
"""
import rclpy
from rclpy.node import Node
import termios

class Go2TeleopCtrlKeyboard(Node):
    def __init__(self):
        super().__init__('teleop_ctrl_keyboard')
        
        
    def destroy_node(self):
        super().destroy_node()


def main(args=None):
    rclpy.init(args=args)
    node = Go2TeleopCtrlKeyboard()
    
    try:
        rclpy.spin(node)
    except KeyboardInterrupt:
        pass
    finally:
        node.destroy_node()
        rclpy.shutdown()


if __name__ == '__main__':
    main()