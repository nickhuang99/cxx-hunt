// header/numbers — <numbers> is C++20 (P0631); must not be usable under -std=c++11
#include <numbers>
#include <cstdio>
int main(){
  std::printf("pi=%d\n", (int)(std::numbers::pi>3.14));
  return 0;
}
