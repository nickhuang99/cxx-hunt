// minimal repro: std::formatter<std::chrono::local_info> (P2592R3 (C++23))  [std=c++20]
#include <chrono>
#include <format>
#include <string>
#include <cstdio>
int main(){ std::chrono::local_info li{}; li.result = std::chrono::local_info::unique;
  std::string s = std::format("{}", li);
  std::printf("%d\n", (int)!s.empty()); }
