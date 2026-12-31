#include <chrono>
#include <format>
#include <cstdio>
int main(){ using namespace std::chrono;
  auto s = std::format("{:%a} {}", weekday{3}, weekday{3});
  printf("[%s]\n", s.c_str()); }
