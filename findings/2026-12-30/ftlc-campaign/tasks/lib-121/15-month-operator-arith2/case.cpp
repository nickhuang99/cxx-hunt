#include <chrono>
#include <cstdio>
int main(){ using namespace std::chrono;
  month m = March + months{2}; month n = m - months{5};
  std::printf("%u %u\n", (unsigned)m, (unsigned)n); }
