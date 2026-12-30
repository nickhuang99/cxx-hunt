#include <chrono>
#include <cstdio>
int main(){ using namespace std::chrono;
  sys_seconds a{seconds{10}};
  auto b = a + seconds{5};
  auto c = milliseconds{500} + b;
  printf("%lld %lld\n", (long long)b.time_since_epoch().count(), (long long)c.time_since_epoch().count()); }
