#include <format>
#include <cstdio>
#include <string>
int main(){ std::string s = std::format("{:>5}", 42);
  std::printf("s=[%s] len=%zu\n", s.c_str(), s.size()); }
