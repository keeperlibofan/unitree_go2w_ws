#!/bin/bash
set -e

echo "=========================================="
echo "  Cyclone DDS 安装配置脚本"
echo "=========================================="

# 验证 ROS2 已存在
if [ ! -f "/opt/ros/humble/setup.bash" ]; then
    echo "错误: ROS2 Humble 未找到!"
    exit 1
fi

echo "ROS2 Humble 已存在，开始配置国内镜像源..."

# 备份原有源
cp /etc/apt/sources.list /etc/apt/sources.list.bak 2>/dev/null || true

# 配置清华大学 Ubuntu Ports 镜像源（ARM64）
cat > /etc/apt/sources.list << 'EOF'
deb https://mirrors.tuna.tsinghua.edu.cn/ubuntu-ports/ jammy main restricted universe multiverse
deb https://mirrors.tuna.tsinghua.edu.cn/ubuntu-ports/ jammy-updates main restricted universe multiverse
deb https://mirrors.tuna.tsinghua.edu.cn/ubuntu-ports/ jammy-backports main restricted universe multiverse
deb https://mirrors.tuna.tsinghua.edu.cn/ubuntu-ports/ jammy-security main restricted universe multiverse
EOF

echo "Ubuntu 镜像源配置完成，开始配置 ROS2 镜像源..."

# 配置 ROS2 清华镜像源
if [ -f "/etc/apt/sources.list.d/ros2.list" ]; then
    cp /etc/apt/sources.list.d/ros2.list /etc/apt/sources.list.d/ros2.list.bak
fi
# 删除官方 ROS2 源（deb822 格式的软链接，优先级比 .list 高）
rm -f /etc/apt/sources.list.d/ros2.sources

# 导入 ROS2 GPG 密钥（解决 NO_PUBKEY 问题）
echo "正在导入 ROS2 GPG 密钥..."
curl -sSL https://raw.githubusercontent.com/ros/rosdistro/master/ros.key | gpg --dearmor -o /usr/share/keyrings/ros-archive-keyring.gpg

echo "deb [signed-by=/usr/share/keyrings/ros-archive-keyring.gpg] https://mirrors.tuna.tsinghua.edu.cn/ros2/ubuntu jammy main" > /etc/apt/sources.list.d/ros2.list

echo "开始安装 Cyclone DDS..."

# 更新包列表
apt-get update

# 安装 Cyclone DDS
echo "正在安装 ros-humble-rmw-cyclonedds-cpp..."
DEBIAN_FRONTEND=noninteractive apt-get install -y ros-humble-rmw-cyclonedds-cpp

# 安装常用开发工具（可选）
echo "正在安装常用 ROS2 工具..."
DEBIAN_FRONTEND=noninteractive apt-get install -y \
    python3-colcon-common-extensions \
    ros-humble-ament-cmake \
    ros-humble-ament-cmake-clang-format \
    vim \
    git \
    wget \
    || echo "部分工具安装失败，继续..."

# 清理缓存
rm -rf /var/lib/apt/lists/*

# 配置 bashrc
echo "配置环境变量..."
grep -q "source /opt/ros/humble/setup.bash" ~/.bashrc || cat >> ~/.bashrc << 'BASHRC'

# ROS2 Humble 环境
source /opt/ros/humble/setup.bash

# Cyclone DDS 配置
export RMW_IMPLEMENTATION=rmw_cyclonedds_cpp
export CYCLONEDDS_URI=file:///workspace/.devcontainer/cyclonedds.xml

# 如果工作空间已编译，自动 source
if [ -f "/workspace/install/setup.bash" ]; then
    source /workspace/install/setup.bash
fi

# ROS2 常用别名
alias cb='colcon build --symlink-install'
alias cbt='colcon build --symlink-install --packages-select'
alias cbc='rm -rf build install log'
alias src='source install/setup.bash'
BASHRC

echo "=========================================="
echo "  Cyclone DDS 安装配置完成!"
echo "=========================================="
echo ""
echo "环境变量已配置："
echo "  RMW_IMPLEMENTATION=rmw_cyclonedds_cpp"
echo "  CYCLONEDDS_URI=file:///workspace/.devcontainer/cyclonedds.xml"
echo ""
echo "重新打开终端或执行 'source ~/.bashrc' 使配置生效"

# 配置 socket buffer（优化 DDS 性能）
echo ""
echo "优化网络参数..."
sysctl -w net.core.rmem_max=8388608 2>/dev/null || echo "警告: 无法设置 rmem_max"
sysctl -w net.core.wmem_max=8388608 2>/dev/null || echo "警告: 无法设置 wmem_max"
