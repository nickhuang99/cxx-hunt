// std::format_kind<R> (C++23, P2286R8, [format.range.fmtkind])
// cppreference: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/format/format_kind.html
// Why: selects how a range is formatted (map/set/sequence/string/debug_string/disabled).
// Batch standard is -std=c++20: gcc/clang reject the name (not a C++20 member). The C++23
// companion probe is n18c23.cpp.
#include <format>
#include <vector>
#include <cstdio>
int main() {
  constexpr auto k = std::format_kind<std::vector<int>>;
  printf("kind=%d\n", (int)k);
  return 0;
}
