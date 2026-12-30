// minimal repro (same code as case.cpp; see result.txt for the three-way matrix)
#include <chrono>
#include <cstdio>
int main(){ using namespace std::chrono;
  zoned_time<seconds> z{"UTC", sys_time<seconds>{seconds{100}}};
  std::hash<zoned_time<seconds>> h;
  printf("%d\n", (int)(h(z) == h(z))); }
