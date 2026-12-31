#include <chrono>
#include <cstdio>
int main(){ using namespace std::chrono;
  auto a = 2024y/March + months{2}; auto b = a - years{1};
  std::printf("%d %u %d %u\n", (int)a.year(), (unsigned)a.month(), (int)b.year(), (unsigned)b.month()); }
