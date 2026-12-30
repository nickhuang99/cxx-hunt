#include <chrono>
#include <format>
#include <cstdio>
int main(){ using namespace std::chrono;
  auto a = 2024y/February/Friday[last];
  std::string s = std::format("{:%Y-%m-%w}", a);
  printf("[%s]", s.c_str()); }
