// std::format_to (C++20, P0645R10)
// cppreference: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/format/format_to.html
// Why: format directly into an output iterator (no intermediate string), returns the advanced iterator.
#include <format>
#include <string>
#include <vector>
#include <cstdio>
#include <iterator>

int main() {
  std::string s;
  auto it = std::format_to(std::back_inserter(s), "[{:03}]", 7);
  *it = '!';
  printf("%s\n", s.c_str());
  char buf[16];
  char* p = std::format_to(buf, "{}+{}", 3, 4);
  *p = '\0';
  printf("%s len=%td\n", buf, p - buf);
  std::vector<char> v;
  std::format_to(std::back_inserter(v), "{:>4}|{}", 7, "x");
  printf("[%.*s]\n", (int)v.size(), v.data());
  std::string s2 = "pre:";
  std::format_to(std::back_inserter(s2), "{}", 9);
  printf("chain=%s\n", s2.c_str());
  return 0;
}
