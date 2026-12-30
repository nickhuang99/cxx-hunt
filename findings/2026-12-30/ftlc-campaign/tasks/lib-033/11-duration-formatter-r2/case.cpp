// std::formatter<duration> (page repeat) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono/duration/formatter.html
#include <chrono>
#include <format>
#include <iostream>
int main(){ using namespace std::chrono;
  std::cout << std::format("{}|{:%Q %q}", minutes{5}, minutes{5}) << "\n";
  return 0; }
