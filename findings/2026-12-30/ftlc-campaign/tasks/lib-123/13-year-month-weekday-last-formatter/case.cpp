#include <chrono>
#include <format>
#include <string>
#include <cstdio>
int main(){ using namespace std::chrono;
  auto y = 2024y/February/Friday[last];
  std::string s = std::format("{}", y);
  std::printf("%s\n", s.c_str()); }
