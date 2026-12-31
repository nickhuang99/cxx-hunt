#include <chrono>
#include <cstdio>
int main(){ using namespace std::chrono;
  auto a = March/Friday[2], b = March/Friday[3];
  std::printf("%d %d\n", (int)(a==a), (int)(a==b)); }
