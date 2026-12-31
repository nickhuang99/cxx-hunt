// minimal repro: std::chrono::high_resolution_clock (N3337 (C++11))  [std=c++20]
#include <chrono>
#include <cstdio>
int main(){ using C = std::chrono::high_resolution_clock;
  auto a = C::now(); auto b = C::now();
  std::printf("%d %d\n", (int)(b >= a), (int)C::is_steady); }
