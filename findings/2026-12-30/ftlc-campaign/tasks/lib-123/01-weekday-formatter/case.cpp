#include <chrono>
#include <format>
#include <string>
#include <cstdio>
int main(){ std::string s = std::format("{}", std::chrono::weekday{3});
  std::printf("%s\n", s.c_str()); }
