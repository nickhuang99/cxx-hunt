// std::formatted_size (C++20, P0645R10)
// cppreference: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/format/formatted_size.html
// Why: size the destination buffer without producing (or allocating) the formatted string.
#include <format>
#include <locale>
#include <string>
#include <cstdio>

int main() {
  printf("%zu\n", (size_t)std::formatted_size("{}", 12345));
  int w = 5;
  printf("%zu\n", (size_t)std::formatted_size("{:>{}}", 42, w));
  printf("%zu\n", (size_t)std::formatted_size("plain"));
  std::locale loc;
  printf("%zu\n", (size_t)std::formatted_size(loc, "{}", 123));
  printf("eq=%d\n", (int)(std::formatted_size("{:+.3f}", 3.14159) == std::format("{:+.3f}", 3.14159).size()));
  return 0;
}
