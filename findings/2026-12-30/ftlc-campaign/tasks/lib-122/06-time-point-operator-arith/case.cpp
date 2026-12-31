#include <chrono>
#include <cstdio>
int main(){ using namespace std::chrono;
  sys_seconds tp{seconds{10}};
  auto a = tp + seconds{5}; auto b = a - seconds{3};
  std::printf("%lld %lld\n", (long long)a.time_since_epoch().count(), (long long)b.time_since_epoch().count()); }
