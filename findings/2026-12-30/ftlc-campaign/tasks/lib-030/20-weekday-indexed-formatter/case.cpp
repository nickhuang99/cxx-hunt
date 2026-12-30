// std::formatter<weekday_indexed> — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono/weekday_indexed/formatter.html
#include <chrono>
#include <format>
#include <iostream>
int main(){ using namespace std::chrono;
  weekday_indexed wi{weekday{3}, 2};
  std::cout << std::format("{}|{:%a}", wi, wi) << "\n";
  return 0; }
