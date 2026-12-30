// std::formatter<day> — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono/day/formatter.html
#include <chrono>
#include <format>
#include <iostream>
int main(){ using namespace std::chrono;
  std::cout << std::format("{}|{:%d}", day(15), day(7)) << "\n";
  return 0; }
