// std::format (C++20, P0645R10)
// cppreference: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/format/format.html
// Why: type-safe printf replacement; format string is checked at compile time via basic_format_string.
#include <format>
#include <string>
#include <cstdio>

int main() {
  printf("%s\n", std::format("{} {} {}", 42, "str", 3.5).c_str());
  printf("%s\n", std::format("[{:>5}] [{:<5}] [{:^5}] [{:05}]", 7, 7, 7, 7).c_str());
  printf("%s\n", std::format("{:x} {:X} {:o} {:b} {:#x}", 255, 255, 8, 5, 255).c_str());
  printf("%s\n", std::format("{:+.3f} {:e} {:g}", 3.14159, 12345.6, 0.0001).c_str());
  printf("%s\n", std::format("{{literal}} {:>{}}", "x", 3).c_str());
  printf("%s\n", std::format("{0}-{0}-{1}", 9, 8).c_str());
  printf("%zu %d\n", std::format(L"{}", 1).size(), (int)(std::format("{}", 7, 8) == "7"));
  return 0;
}
