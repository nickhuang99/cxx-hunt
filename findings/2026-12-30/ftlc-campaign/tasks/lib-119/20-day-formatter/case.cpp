#include <chrono>
#include <format>
#include <string>
#include <cstdio>
int main(){ std::string s = std::format("{}", std::chrono::day{5});
  std::string t = std::format("{:%d}", std::chrono::day{5});
  std::printf("%s %s\n", s.c_str(), t.c_str()); }
