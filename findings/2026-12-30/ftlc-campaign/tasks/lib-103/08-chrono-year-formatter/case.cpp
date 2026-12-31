#include <chrono>
#include <format>
#include <cstdio>
int main(){ auto s = std::format("{}", std::chrono::year{2026});
  printf("[%s]\n", s.c_str()); }
