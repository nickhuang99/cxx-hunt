#include <chrono>
#include <cstdio>
int main(){ using namespace std::chrono;
  auto a = month_day_last{March}, b = month_day_last{February};
  std::printf("%d %d %d\n", (int)(a==a), (int)(a!=b), (int)((b<=>a)<0)); }
