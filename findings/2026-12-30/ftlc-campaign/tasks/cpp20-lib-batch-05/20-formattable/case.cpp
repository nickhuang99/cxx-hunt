// std::formattable<T, CharT> (C++23, P2286R8, [format.formattable])
// cppreference: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/format/formattable.html
// Why: concept that constrains range formatters / format functions to formattable element types.
// Batch standard is -std=c++20: gcc/clang reject the name (not a C++20 member). The C++23
// companion probe is n20c23.cpp.
#include <format>
#include <vector>
#include <cstdio>
int main() {
  printf("%d %d\n", (int)std::formattable<int, char>, (int)std::formattable<std::vector<int>, char>);
  return 0;
}
