#include <chrono>
#include <format>
#include <string>
#include <cstdio>
int main(){ std::string s = std::format("{:%m}", std::chrono::month{3});
  std::string t = std::format("{}", std::chrono::month{3});
  std::printf("%s %s\n", s.c_str(), t.c_str()); }
