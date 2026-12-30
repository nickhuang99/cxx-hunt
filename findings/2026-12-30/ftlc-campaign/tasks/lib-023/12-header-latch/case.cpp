#include <latch>
#include <cstdio>
#include <thread>
int main(){
  std::latch l(3);
  bool before = l.try_wait();
  l.count_down(2);
  std::printf("before=%d mid=%d\n", (int)before, (int)l.try_wait());
  l.count_down();
  l.wait();
  std::printf("after=%d\n", (int)l.try_wait());
  std::latch l3(2);
  std::thread t3([&]{ l3.arrive_and_wait(); });
  l3.arrive_and_wait();
  t3.join();
  std::printf("aa=%d\n", (int)l3.try_wait());
  std::latch l0(0); l0.wait(); std::printf("zero=%d\n", (int)l0.try_wait());
  std::latch l4(1); std::printf("op=%d\n", (int)(l4.max() >= 1));
}
