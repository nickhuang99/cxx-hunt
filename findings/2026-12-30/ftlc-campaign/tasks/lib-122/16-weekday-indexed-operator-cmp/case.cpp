#include <chrono>
#include <cstdio>
int main(){ using namespace std::chrono;
  weekday_indexed a{Friday, 1}, b{Friday, 2};
  std::printf("%d %d\n", (int)(a==a), (int)(a==b)); }
