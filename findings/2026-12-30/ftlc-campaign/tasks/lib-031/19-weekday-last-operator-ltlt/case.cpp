// operator<<(weekday_last) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono/weekday_last/operator_ltlt.html
#include <chrono>
#include <sstream>
#include <iostream>
int main(){ using namespace std::chrono;
  std::ostringstream os; os << weekday_last{weekday{3}} << "|" << weekday_last{weekday{0}};
  std::cout << os.str() << "\n";
  return 0; }
