#include <chrono>
#include <cstdio>
int main(){ using namespace std::chrono;
  weekday wd{5}; weekday_indexed wi{wd, 2};
  std::printf("wd=%u idx=%u ok=%d\n", wd.c_encoding(), wi.index(), (int)wi.ok()); }
