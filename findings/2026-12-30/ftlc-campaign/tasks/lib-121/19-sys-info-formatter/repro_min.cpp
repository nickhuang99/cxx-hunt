// minimal repro: std::formatter<std::chrono::sys_info> (P2592R3 (C++23))  [std=c++20]
#include <chrono>
#include <format>
#include <string>
#include <cstdio>
int main(){ std::chrono::sys_info si{};
  std::string s = std::format("{}", si);
  std::printf("%d\n", (int)!s.empty()); }
