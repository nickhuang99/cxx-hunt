#include <chrono>
#include <format>
#include <string>
#include <cstdio>
int main(){ std::chrono::month_day_last mdl{std::chrono::March};
  std::string s = std::format("{}", mdl);
  std::printf("%s\n", s.c_str()); }
