#include <chrono>
#include <format>
#include <string>
#include <cstdio>
int main(){ std::chrono::weekday_last wl{std::chrono::Friday};
  std::string s = std::format("{}", wl);
  std::printf("%s\n", s.c_str()); }
