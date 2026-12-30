#include <chrono>
#include <cstdio>
int main(){ using namespace std::chrono;
  sys_seconds a{seconds{5}};
  a += minutes{1}; a -= seconds{3};
  printf("%lld\n", (long long)a.time_since_epoch().count());
  ++a; a--;
  printf("%lld\n", (long long)a.time_since_epoch().count()); }
