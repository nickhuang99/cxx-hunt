#include <chrono>
#include <cstdio>
int main(){ using namespace std::chrono;
  auto a = 2024y/March/15d, b = 2024y/March/16d;
  std::printf("%d %d %d\n", (int)(a<b), (int)(a==a), (int)((a<=>b)<0)); }
