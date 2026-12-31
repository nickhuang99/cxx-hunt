#include <chrono>
#include <cstdio>
int main(){ using namespace std::chrono;
  sys_seconds a{seconds{10}}, b{seconds{20}};
  std::printf("%d %d %d\n", (int)(a<b), (int)(a==a), (int)((a<=>b)<0)); }
