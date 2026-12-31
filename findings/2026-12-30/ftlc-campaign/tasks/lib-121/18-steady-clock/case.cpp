#include <chrono>
#include <cstdio>
int main(){ auto a = std::chrono::steady_clock::now();
  auto b = std::chrono::steady_clock::now();
  std::printf("%d %d\n", (int)(b >= a), (int)std::chrono::steady_clock::is_steady); }
