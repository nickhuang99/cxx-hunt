#include <chrono>
#include <cstdio>
int main(){ using namespace std::chrono;
  auto a = 2024y/February/last, b = 2025y/February/last;
  std::printf("%d %d %d\n", (int)(a<b), (int)(a==a), (int)(a!=b)); }
