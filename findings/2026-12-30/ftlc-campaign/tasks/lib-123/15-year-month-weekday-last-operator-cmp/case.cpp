#include <chrono>
#include <cstdio>
int main(){ using namespace std::chrono;
  auto a = 2024y/February/Friday[last], b = 2025y/February/Friday[last];
  std::printf("%d %d %d\n", (int)(a==a), (int)(a==b), (int)(a!=b)); }
