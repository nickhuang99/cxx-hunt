// std::formatter<month> — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono/month/formatter.html
#include <chrono>
#include <format>
#include <iostream>
int main(){ using namespace std::chrono;
  std::cout << std::format("{}|{:%b}|{:%B}", month{3}, month{3}, month{3}) << "\n";
  return 0; }
