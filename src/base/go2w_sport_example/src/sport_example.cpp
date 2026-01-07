#include <cmath>
#include <signal.h>
#include <unistd.h>
#include <iostream>

#include <unitree/robot/go2/sport/sport_client.hpp>

bool stopped = false;

void sigint_handler(int sig)
{
  if (sig == SIGINT)
  {
    stopped = true;
  }
}

int main(int argc, char **argv)
{
  if (argc < 2)
  {
    std::cout << "Usage: " << argv[0] << " networkInterface" << std::endl;
    exit(-1);
  }
  
  std::cout << "[INFO] Initializing channel with interface: " << argv[1] << std::endl;
  unitree::robot::ChannelFactory::Instance()->Init(0, argv[1]);
  //argv[1]由终端传入，为机器人连接的网卡名称
  std::cout << "[INFO] Channel initialized successfully" << std::endl;

  //创建一个sport_client对象
  std::cout << "[INFO] Creating SportClient..." << std::endl;
  unitree::robot::go2::SportClient sport_client;
  sport_client.SetTimeout(10.0f); //超时时间
  std::cout << "[INFO] Initializing SportClient..." << std::endl;
  sport_client.Init(); //初始化sport client
  std::cout << "[INFO] SportClient initialized successfully" << std::endl;

  double t = 0; //程序运行时间
  double dt = 0.01; //控制步长

  //创建一个signal对象用于捕获程序退出的信号
  signal(SIGINT, sigint_handler);
  std::cout << "[INFO] Starting control loop..." << std::endl;

  while (1)
  {
    t += dt;
    //姿态跟踪一个三角函数轨迹
    double roll = 0.2 * sin(2 * t);
    double pitch = 0.2 * cos(2 * t) - 0.2;
    sport_client.Euler(roll, pitch, 0.);
    sport_client.BalanceStand();
    usleep(int(dt * 1000000));
    if(stopped)
    {
      break;
    }

  }
  //程序退出时复位姿态
  std::cout << "[INFO] Resetting pose and exiting..." << std::endl;
  sport_client.Euler(0, 0, 0);
  std::cout << "[INFO] Program finished" << std::endl;
  return 0;
}
