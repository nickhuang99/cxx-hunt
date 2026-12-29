// P1774R8 attribute [[assume]]
#include <cstdio>
int g_calls = 0;
int side(int x) { ++g_calls; return x; }
int f(int x) {
  [[assume(x > 0)]];              // C++23 [dcl.attr.assume]: assumption, not evaluated
  return x * 2;
}
int main() {
  int y = 3;
  [[assume(y == 3)]];
  [[assume(side(y) == 3)]];        // side() must NOT be called by the assumption
  std::printf("%d %d %d\n", f(21), y, g_calls);
}
