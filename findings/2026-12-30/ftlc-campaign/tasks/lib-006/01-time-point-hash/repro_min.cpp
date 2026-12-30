// minimal repro (same code as case.cpp; see result.txt for the three-way matrix)
#include <chrono>
#include <cstdio>
int main(){ using namespace std::chrono;
  sys_time<milliseconds> t{milliseconds{1234567}};
  std::hash<sys_time<milliseconds>> h;
  printf("%d\n", (int)(h(t) == h(t))); }
