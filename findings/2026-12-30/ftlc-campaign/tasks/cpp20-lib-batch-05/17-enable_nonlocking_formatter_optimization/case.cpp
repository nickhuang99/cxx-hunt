// std::enable_nonlocking_formatter_optimization<T> (C++23, [format.formatter.locking])
// cppreference: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/format/enable_nonlocking_formatter_optimization.html
// Why: lets std::print format an argument without holding the stream lock (C++23 library entity).
// Batch standard is -std=c++20: gcc/clang reject the name (not a C++20 member). The C++23
// companion probe is n17c23.cpp.
#include <format>
#include <cstdio>
int main() {
  constexpr bool b = std::enable_nonlocking_formatter_optimization<int>;
  printf("nl=%d\n", (int)b);
  return 0;
}
