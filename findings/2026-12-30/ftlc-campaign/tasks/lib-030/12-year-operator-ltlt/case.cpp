// operator<<(year) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono/year/operator_ltlt.html
#include <chrono>
#include <sstream>
#include <iostream>
int main(){ using namespace std::chrono;
  std::ostringstream os; os << year{2024} << "|" << year{1999} << "|" << year{-1};
  std::cout << os.str() << "\n";
  return 0; }
