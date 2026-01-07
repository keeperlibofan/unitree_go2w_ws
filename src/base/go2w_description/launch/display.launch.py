from launch import LaunchDescription
from launch_ros.actions import Node
from launch_ros.parameter_descriptions import ParameterValue
from ament_index_python.packages import get_package_share_directory
from launch.substitutions import Command, LaunchConfiguration
from launch.actions import DeclareLaunchArgument
from launch.conditions import IfCondition

import os

def generate_launch_description():
    go2w_description_pkg = get_package_share_directory('go2w_description')

    # 声明 launch 参数
    use_joint_state_publisher = DeclareLaunchArgument(
        name="use_joint_state_publisher",
        default_value="true"
    )

    model = DeclareLaunchArgument(
        name="urdf_path",
        default_value=os.path.join(go2w_description_pkg, "urdf", "go2w_description.urdf.xacro")
    )

    # 使用 xacro 读取 urdf 文件里面的内容
    robot_desc = ParameterValue(Command(["xacro ", LaunchConfiguration("urdf_path")]), value_type=str)

    # 发布机器人状态
    robot_state_publisher = Node(
        package='robot_state_publisher',
        executable='robot_state_publisher',
        parameters=[{'robot_description': robot_desc}],
    )

    # 发布关节状态
    joint_state_publisher = Node(
        package='joint_state_publisher',
        executable='joint_state_publisher',
        condition=IfCondition(LaunchConfiguration('use_joint_state_publisher')),
    )
    
    twist_bridge = Node(
        package='go2w_twist_bridge',
        executable='twist_bridge',
    )
    
    driver = Node(
        package='go2w_driver',
        executable='driver',
    )
    return LaunchDescription([
        use_joint_state_publisher,
        model,
        twist_bridge,
        driver,
        robot_state_publisher,
        joint_state_publisher,
    ])
