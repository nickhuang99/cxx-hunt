#include <chrono>
#include <format>
#include <string>
#include <cstdio>
int main(){ std::chrono::month_day md{std::chrono::March, std::chrono::day{15}};
  std::string s = std::format("{:%m-%d}", md);
  std::printf("%s\n", s.c_str()); }
