#include <chrono>
#include <cstdio>
int main(){ using namespace std::chrono;
  month_day a{March, day{5}}, b{March, day{6}};
  std::printf("%d %d %d\n", (int)(a<b), (int)(a==b), (int)((a<=>b)!=0)); }
