#include <chrono>
#include <cstdio>
int main(){ using namespace std::chrono;
  sys_seconds a{seconds{5}}; a += seconds{2}; a -= seconds{1};
  std::printf("%lld\n", (long long)a.time_since_epoch().count()); }
