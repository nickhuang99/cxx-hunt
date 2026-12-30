#include <chrono>
#include <format>
#include <locale>
#include <cstdio>
// P2419R2: clarify handling of encodings in localized formatting of chrono types
int main(){ std::chrono::sys_days d = std::chrono::year{2025}/std::chrono::March/15;
  auto s = std::format(std::locale("C"), "{:%a %b %d}", d);
  auto t = std::format("{:%a %b %d}", d);
  std::printf("%s|%s\n", s.c_str(), t.c_str()); }
