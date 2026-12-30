#include <concepts>
#include <cstdio>
int main(){ auto f = [](int x){ return x > 0; };
  std::printf("pred=%d inv=%d\n", (int)std::predicate<decltype(f), int>, (int)std::invocable<decltype(f), int>); }
