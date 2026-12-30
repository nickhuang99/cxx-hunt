// month operator+=/-= months — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono/month/operator_arith_2.html
#include <chrono>
#include <iostream>
int main(){ using namespace std::chrono;
  month m{11}; m += months{3}; month m2 = m; m -= months{5};
  std::cout << (unsigned)m2 << "|" << (unsigned)m << "|" << (unsigned)(month{1} - months{1}) << "\n";
  return 0; }
