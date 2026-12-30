// std::chrono::operator<<(day) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono/day/operator_ltlt.html
#include <chrono>
#include <sstream>
#include <iostream>
int main(){ using namespace std::chrono;
  std::ostringstream os; os << day(15) << "|" << day(1) << "|" << day(31) << "|" << day(0);
  std::cout << os.str() << "\n";
  return 0; }
