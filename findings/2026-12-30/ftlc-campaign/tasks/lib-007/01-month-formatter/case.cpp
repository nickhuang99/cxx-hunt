#include <chrono>
#include <format>
#include <cstdio>
int main(){ auto s = std::format("{:%b} {}", std::chrono::month{3}, std::chrono::month{3});
  printf("[%s]\n", s.c_str()); }
