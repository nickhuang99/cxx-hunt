#include <chrono>
#include <cstdio>
int main(){ using C = std::chrono::high_resolution_clock;
  auto a = C::now(); auto b = C::now();
  std::printf("%d %d\n", (int)(b >= a), (int)C::is_steady); }
