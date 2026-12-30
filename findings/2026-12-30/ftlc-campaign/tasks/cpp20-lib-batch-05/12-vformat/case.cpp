// std::vformat (C++20, P0645R10)
// cppreference: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/format/vformat.html
// Why: format with a RUNTIME format string (no compile-time checking) using a type-erased argument list.
#include <format>
#include <locale>
#include <string>
#include <cstdio>

int main() {
  int a = 7; double b = 1.5;
  std::string fmt = "{0}-{1}-{0}";
  printf("[%s]\n", std::vformat(fmt, std::make_format_args(a, b)).c_str());
  std::locale loc;
  printf("[%s]\n", std::vformat(loc, "{}", std::make_format_args(a)).c_str());
  const char* bad[] = {"{", "}", "{:s}", "{0} {}", "{} {}", "{:q}"};
  for (const char* f : bad) {
    std::string fs = f;
    try { std::string r = std::vformat(fs, std::make_format_args(a)); printf("ok[%s]", r.c_str()); }
    catch (const std::format_error&) { printf("err"); }
  }
  printf("\n");
  return 0;
}
