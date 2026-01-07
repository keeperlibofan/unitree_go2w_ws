# GO2 Sport Example 包

这是一个用于运行 Unitree GO2 机器人 Sport 客户端例子的 ROS2 包。

## 功能

该程序让机器人执行如下动作：
- 机器人身体跟踪一个三角函数轨迹
- 使用 `Euler` 方法控制机器人的欧拉角
- 使用 `BalanceStand` 保持平衡姿态
- 支持 Ctrl+C 优雅退出

## 编译

```bash
cd /home/nubot/repository/unitree_go2_ws
colcon build --packages-select go2w_sport_example
```

## 运行

需要提供网卡名称作为参数，例如：

```bash
# 首先加载环境
source install/setup.bash

# 运行程序
ros2 run go2w_sport_example sport_example eth0
```

其中 `eth0` 是连接到机器人的网卡名称。可以用 `ifconfig` 或 `ip addr` 查看网卡名称。

## 参数说明

- `networkInterface`: 连接到机器人的网卡名称（必需）

## 程序说明

- 超时时间：10.0秒
- 控制步长：0.01秒（100Hz）
- Euler 角跟踪三角函数轨迹
- 按 Ctrl+C 退出程序

