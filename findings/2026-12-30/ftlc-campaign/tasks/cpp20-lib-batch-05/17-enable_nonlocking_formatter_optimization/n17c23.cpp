// companion probe at -std=c++23: gcc/clang provide the variable template, ftlc does not.
#include <format>
#include <cstdio>
int main() {
  constexpr bool b = std::enable_nonlocking_formatter_optimization<int>;
  printf("nl=%d\n", (int)b);
  return 0;
}
