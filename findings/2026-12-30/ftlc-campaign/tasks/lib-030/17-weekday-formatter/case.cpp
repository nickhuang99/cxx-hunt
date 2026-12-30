// std::formatter<weekday> — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono/weekday/formatter.html
#include <chrono>
#include <format>
#include <iostream>
int main(){ using namespace std::chrono;
  std::cout << std::format("{}|{:%a}|{:%u}", weekday{3}, weekday{3}, weekday{3}) << "\n";
  return 0; }
