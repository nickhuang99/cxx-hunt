#include <chrono>
#include <cstdio>
int main(){ using namespace std::chrono;
  auto a = 2024y/March, b = 2024y/April;
  std::printf("%d %d %d\n", (int)(a<b), (int)(a==a), (int)((a<=>b)<0)); }
