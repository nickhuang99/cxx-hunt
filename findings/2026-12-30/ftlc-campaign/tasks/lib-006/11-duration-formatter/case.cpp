#include <chrono>
#include <format>
#include <cstdio>
int main(){ using namespace std::chrono;
  auto s = std::format("{} {:%S}", milliseconds{1500}, milliseconds{1500});
  printf("[%s]\n", s.c_str()); }
