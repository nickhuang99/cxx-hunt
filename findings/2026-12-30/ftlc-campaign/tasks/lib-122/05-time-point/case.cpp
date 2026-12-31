#include <chrono>
#include <cstdio>
int main(){ using namespace std::chrono;
  time_point<system_clock, seconds> tp{seconds{42}};
  std::printf("%lld\n", (long long)tp.time_since_epoch().count()); }
