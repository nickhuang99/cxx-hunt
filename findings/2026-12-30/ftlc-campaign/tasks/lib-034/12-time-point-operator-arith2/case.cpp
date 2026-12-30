#include <chrono>
#include <cstdio>
int main(){ using namespace std::chrono;
  sys_seconds a{seconds{10}}, b{seconds{30}};
  auto d = b - a;
  printf("%lld %lld\n", (long long)d.count(), (long long)(a - b).count()); }
