#include <chrono>
#include <format>
#include <string>
#include <cstdio>
int main(){ std::string s = std::format("{:%H:%M:%S}", std::chrono::seconds{3661});
  std::printf("%s\n", s.c_str()); }
