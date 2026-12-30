// year_month operator+= — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono/year_month/operator_arith_2.html
#include <chrono>
#include <iostream>
int main(){ using namespace std::chrono;
  year_month ym{year{2024}, March}; ym += months{11}; year_month ym2 = ym; ym += years{1}; ym -= months{2};
  std::cout << (int)ym2.year() << "/" << (unsigned)ym2.month() << "|" << (int)ym.year() << "/" << (unsigned)ym.month() << "\n";
  return 0; }
