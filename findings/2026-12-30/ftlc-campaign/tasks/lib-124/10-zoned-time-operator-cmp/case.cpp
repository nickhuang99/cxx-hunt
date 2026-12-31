#include <chrono>
#include <cstdio>
int main(){ using namespace std::chrono;
  zoned_time<seconds> a{"UTC", sys_seconds{seconds{0}}}, b{"UTC", sys_seconds{seconds{1}}};
  std::printf("%d %d\n", (int)(a==a), (int)(a==b)); }
