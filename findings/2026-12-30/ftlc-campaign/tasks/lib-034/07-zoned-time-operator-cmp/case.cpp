#include <chrono>
#include <cstdio>
int main(){ using namespace std::chrono;
  const time_zone* tz = locate_zone("UTC");
  zoned_time a{tz, sys_seconds{seconds{100}}}, b{tz, sys_seconds{seconds{200}}};
  printf("%d %d %d %d\n", (int)(a==a), (int)(a!=b), (int)(a==b), (int)(b==a)); }
