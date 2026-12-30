// min repro: std::exchange(const int&, int) must be ill-formed (assignment to const)
#include <utility>
#include <cstdio>
int main() {
  const int a = 5;
  int r = std::exchange(a, 9);
  std::printf("r=%d a=%d\n", r, a);
  return 0;
}
