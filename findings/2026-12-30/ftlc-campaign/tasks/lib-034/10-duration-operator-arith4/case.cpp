#include <chrono>
#include <cstdio>
int main(){ using namespace std::chrono;
  seconds a{10}, b{3};
  auto q = a / b; auto r = a % b;
  printf("%d %d %d %d\n", (int)(q == 3), (int)(r == seconds{1}), (int)std::is_same_v<decltype(q), long>, (int)std::is_same_v<decltype(r), seconds>); }
