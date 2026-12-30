// std::formatter<year> — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono/year/formatter.html
#include <chrono>
#include <format>
#include <iostream>
int main(){ using namespace std::chrono;
  std::cout << std::format("{}|{:%Y}", year{2024}, year{7}) << "\n";
  return 0; }
