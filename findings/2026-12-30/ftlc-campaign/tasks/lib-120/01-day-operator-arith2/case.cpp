#include <chrono>
#include <cstdio>
int main(){ using namespace std::chrono;
  day d = day{5} + days{3};
  day e = day{20} - days{10};
  std::printf("%u %u\n", (unsigned)d, (unsigned)e); }
