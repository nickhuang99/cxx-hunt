#include <chrono>
#include <format>
#include <string>
#include <cstdio>
int main(){ std::string s = std::format("{}", std::chrono::seconds{90});
  std::printf("%s\n", s.c_str()); }
