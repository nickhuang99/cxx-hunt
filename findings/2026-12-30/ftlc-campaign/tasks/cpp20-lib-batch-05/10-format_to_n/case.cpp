// std::format_to_n (C++20, P0645R10)
// cppreference: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/format/format_to_n.html
// Why: bounded formatting into a fixed buffer while reporting how many characters WOULD be written.
#include <format>
#include <string>
#include <cstdio>
#include <iterator>

int main() {
  char buf[4] = {};
  auto r = std::format_to_n(buf, 3, "{}-{}", 12345, 7);
  printf("a size=%td n=%td buf=%c%c%c\n", r.size, r.out - buf, buf[0], buf[1], buf[2]);
  char z[4] = {'a','b','c',0};
  auto r0 = std::format_to_n(z, 0, "{}", 12345);
  printf("b size=%td n=%td buf=%c%c%c\n", r0.size, r0.out - z, z[0], z[1], z[2]);
  char big[16] = {};
  auto rb = std::format_to_n(big, 16, "{}", 99);
  *rb.out = '\0';
  printf("c size=%td out=%s\n", rb.size, big);
  std::string s;
  auto rs = std::format_to_n(std::back_inserter(s), 2, "{}", 12345);
  printf("d size=%td s=%s\n", rs.size, s.c_str());
  return 0;
}
