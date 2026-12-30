// year operator+=/-= years — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono/year/operator_arith_2.html
#include <chrono>
#include <iostream>
int main(){ using namespace std::chrono;
  year y{2024}; y += years{3}; year y2 = y; y -= years{10};
  std::cout << (int)y2 << "|" << (int)y << "|" << (int)(year{2024} + years{1}) << "\n";
  return 0; }
