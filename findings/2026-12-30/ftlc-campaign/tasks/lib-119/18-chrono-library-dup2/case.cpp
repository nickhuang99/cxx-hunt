#include <chrono>
#include <cstdio>
int main(){ using namespace std::chrono;
  auto ymd = 2023y/December/31d; auto wd = weekday{ymd};
  std::printf("%u %u\n", (unsigned)ymd, (unsigned)wd.c_encoding()); }
