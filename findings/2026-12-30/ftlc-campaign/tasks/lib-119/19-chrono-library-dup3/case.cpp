#include <chrono>
#include <cstdio>
int main(){ using namespace std::chrono;
  std::printf("%d %d %d\n", (int)steady_clock::is_steady, (int)system_clock::is_steady,
     (int)(steady_clock::now().time_since_epoch().count() >= 0)); }
