// minimal repro: std::formatter<std::chrono::file_time> (P1361R2 / P2592R3)  [std=c++20]
#include <chrono>
#include <format>
#include <string>
#include <cstdio>
int main(){ std::chrono::file_time<std::chrono::seconds> t{std::chrono::seconds{100}};
  std::string s = std::format("{:%Y-%m-%d}", t);
  std::printf("%s\n", s.c_str()); }
