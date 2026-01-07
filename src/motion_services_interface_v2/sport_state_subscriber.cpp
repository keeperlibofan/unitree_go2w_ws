#include <unitree/idl/go2/SportModeState_.hpp>
#include <unitree/robot/channel/channel_subscriber.hpp>
#include <iostream>
#include <unistd.h>
#include <ctime>

//高层状态topic，其中rt表示实时，lf表示低频
#define TOPIC_HIGHSTATE "rt/lf/sportmodestate"

using namespace unitree::robot;

int message_count = 0;

//获取运动状态的回调函数
void HighStateHandler(const void* message)
{
  message_count++;
  unitree_go::msg::dds_::SportModeState_ state = *(unitree_go::msg::dds_::SportModeState_*)message;

  //打印输出机器狗位置
  std::cout << "[Message " << message_count << "] position: "
           << state.position()[0] << ", "
           << state.position()[1] << ", "
           << state.position()[2] << std::endl;
  //打印输出机器狗姿态四元数 (w,x,y,z)
  std::cout << "quaternion: "
           << state.imu_state().quaternion()[0] << ", "
           << state.imu_state().quaternion()[1] << ", "
           << state.imu_state().quaternion()[2] << ", "
           << state.imu_state().quaternion()[3] << std::endl;
  std::cout.flush();
}


int main()
{
  //初始化sdk接口
  std::string networkInterface = "eno1";//机器人连接的网卡名称
  std::cout << "[INFO] Initializing channel with interface: " << networkInterface << std::endl;
  std::cout.flush();
  unitree::robot::ChannelFactory::Instance()->Init(0, networkInterface);
  std::cout << "[INFO] Channel initialized successfully" << std::endl;
  std::cout.flush();

  //创建一个Subscriber
  std::cout << "[INFO] Creating subscriber for topic: " << TOPIC_HIGHSTATE << std::endl;
  std::cout.flush();
  ChannelSubscriber<unitree_go::msg::dds_::SportModeState_> suber(TOPIC_HIGHSTATE);

  //初始化Channel
  std::cout << "[INFO] Initializing channel subscriber..." << std::endl;
  std::cout.flush();
  suber.InitChannel(HighStateHandler);
  std::cout << "[INFO] Subscriber initialized, listening to sport mode state..." << std::endl;
  std::cout.flush();

  int counter = 0;
  while(1)
  {
    usleep(1000000); // 每1秒打印一次状态
    counter++;
    if (counter % 10 == 0) // 每10秒打印一次
    {
      std::cout << "[HEARTBEAT] Program still running, received " << message_count << " messages so far" << std::endl;
      std::cout.flush();
    }
  }

  return 0;
}
