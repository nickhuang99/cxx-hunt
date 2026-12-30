// operator<<(month_day_last) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono/month_day_last/operator_ltlt.html
#include <chrono>
#include <sstream>
#include <iostream>
int main(){ using namespace std::chrono;
  std::ostringstream os; os << month_day_last{March} << "|" << month_day_last{December};
  std::cout << os.str() << "\n";
  return 0; }
