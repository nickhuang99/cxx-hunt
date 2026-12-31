#include <chrono>
#include <format>
#include <cstdio>
int main(){ auto s = std::format("{}", std::chrono::day{15});
  printf("[%s]\n", s.c_str()); }
