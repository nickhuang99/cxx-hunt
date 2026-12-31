#include <chrono>
#include <cstdio>
int main(){ using namespace std::chrono;
  auto a = 2024y/February/Friday[last] + months{1};
  std::printf("%d %u\n", (int)a.year(), (unsigned)a.month()); }
