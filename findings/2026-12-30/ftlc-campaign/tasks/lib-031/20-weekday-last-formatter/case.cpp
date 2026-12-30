// std::formatter<weekday_last> — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono/weekday_last/formatter.html
#include <chrono>
#include <format>
#include <iostream>
int main(){ using namespace std::chrono;
  weekday_last wl{weekday{3}};
  std::cout << std::format("{}|{:%a}", wl, wl) << "\n";
  return 0; }
