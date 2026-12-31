#include <chrono>
#include <format>
#include <string>
#include <cstdio>
int main(){ using namespace std::chrono;
  year_month ym{2024y, March};
  std::string s = std::format("{}", ym);
  std::printf("%s\n", s.c_str()); }
