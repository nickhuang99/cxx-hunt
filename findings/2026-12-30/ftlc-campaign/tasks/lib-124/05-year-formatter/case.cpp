#include <chrono>
#include <format>
#include <string>
#include <cstdio>
int main(){ std::string s = std::format("{}", std::chrono::year{2024});
  std::string t = std::format("{:%Y}", std::chrono::year{2024});
  std::printf("%s %s\n", s.c_str(), t.c_str()); }
