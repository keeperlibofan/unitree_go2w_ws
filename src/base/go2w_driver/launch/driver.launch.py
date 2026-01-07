import os
from launch import LaunchDescription
from launch.actions import IncludeLaunchDescription, DeclareLaunchArgument
from launch.launch_description_sources import PythonLaunchDescriptionSource
from launch.conditions import IfCondition
from launch.substitutions import LaunchConfiguration
from launch_ros.actions import Node
from ament_index_python.packages import get_package_share_directory


def generate_launch_description():
    """启动 Go2 机器人驱动和 RViz 可视化"""

    go2w_desc_pkg = get_package_share_directory('go2w_description')
    go2w_driver_pkg = get_package_share_directory('go2w_driver')

    # 声明参数：是否启动 RViz2
    use_rviz = DeclareLaunchArgument(
        name='use_rviz',
        default_value='true',
        description='是否启动 RViz2 可视化'
    )

    # 包含机器人描述和 state publisher
    include_display = IncludeLaunchDescription(
        PythonLaunchDescriptionSource(
            os.path.join(
                go2w_desc_pkg,
                'launch',
                'display.launch.py'
            )
        )
    )

    # 启动驱动节点
    driver_node = Node(
        package='go2w_driver',
        executable='driver',
        name='go2w_driver_node',
        output='screen',
    )

    # 启动 RViz2（条件启动）
    rviz2_node = Node(
        package='rviz2',
        executable='rviz2',
        arguments=[
            '-d', os.path.join(
                go2w_driver_pkg,
                'rviz',
                'display.rviz'
            )
        ],
        condition=IfCondition(LaunchConfiguration('use_rviz'))
    )

    return LaunchDescription([
        use_rviz,
        include_display,
        driver_node,
        rviz2_node,
    ])
