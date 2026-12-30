#include <chrono>
#include <format>
#include <cstdio>
int main(){ using namespace std::chrono;
  auto s = std::format("{}", weekday_indexed{weekday{1}, 2});
  printf("[%s]\n", s.c_str()); }
