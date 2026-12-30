// std::vformat_to (C++20, P0645R10)
// cppreference: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/format/vformat_to.html
// Why: runtime format string + arbitrary output iterator (no intermediate std::string).
#include <format>
#include <locale>
#include <string>
#include <cstdio>
#include <iterator>

int main() {
  int a = 7; double b = 1.5;
  std::string fmt = "{}-{}";
  std::string out = "pre:";
  auto it = std::vformat_to(std::back_inserter(out), fmt, std::make_format_args(a, b));
  (void)it;
  printf("[%s]\n", out.c_str());
  char buf[32];
  char* p = std::vformat_to(buf, fmt, std::make_format_args(a, b));
  *p = '\0';
  printf("[%s] len=%td\n", buf, p - buf);
  std::locale loc; std::string o2;
  std::vformat_to(std::back_inserter(o2), loc, "{}", std::make_format_args(a));
  printf("[%s]\n", o2.c_str());
  std::string o3; std::string bad = "{";
  try { std::vformat_to(std::back_inserter(o3), bad, std::make_format_args(a)); printf("nothrow\n"); }
  catch (const std::format_error&) { printf("threw\n"); }
  return 0;
}
