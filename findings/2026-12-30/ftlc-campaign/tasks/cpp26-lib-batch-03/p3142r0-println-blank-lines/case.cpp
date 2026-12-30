#include <print>
#include <cstdio>
// P3142R0: printing blank lines with std::println()
int main() {
  std::println("a");
  std::println();
  std::println("b");
  std::println(); std::println();
  std::println(stdout, "c");
  std::println(stdout);
  return 0;
}
