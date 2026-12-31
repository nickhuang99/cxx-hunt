#include <chrono>
#include <cstdio>
int main(){ using namespace std::chrono;
  sys_seconds a{seconds{30}}, b{seconds{10}};
  std::printf("%lld\n", (long long)(a - b).count()); }
