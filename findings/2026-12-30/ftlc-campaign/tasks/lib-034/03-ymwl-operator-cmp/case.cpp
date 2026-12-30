#include <chrono>
#include <cstdio>
int main(){ using namespace std::chrono;
  auto a = 2024y/February/Friday[last];
  auto b = 2024y/February/Friday[last];
  auto c = 2025y/February/Friday[last];
  printf("%d %d %d %d\n", (int)(a==b), (int)(a!=c), (int)(a==c), (int)(b==a)); }
