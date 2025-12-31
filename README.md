# C++包（与Unitree API通信）
ros2 pkg create my_robot --build-type ament_cmake --dependencies rclcpp unitree_api --node-name controller

# Python包
ros2 pkg create my_robot_py --build-type ament_python --dependencies rclpy unitree_api --node-name controller

# 不自动生成节点文件
ros2 pkg create my_utils --build-type ament_cmake --dependencies rclcpp