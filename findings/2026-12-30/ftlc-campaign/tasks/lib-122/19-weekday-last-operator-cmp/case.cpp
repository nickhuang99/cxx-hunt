#include <chrono>
#include <cstdio>
int main(){ using namespace std::chrono;
  weekday_last a{Friday}, b{Monday};
  std::printf("%d %d\n", (int)(a==a), (int)(a==b)); }
