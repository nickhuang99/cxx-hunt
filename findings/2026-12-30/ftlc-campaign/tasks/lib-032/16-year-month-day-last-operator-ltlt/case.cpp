// operator<<(year_month_day_last) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono/year_month_day_last/operator_ltlt.html
#include <chrono>
#include <sstream>
#include <iostream>
int main(){ using namespace std::chrono;
  std::ostringstream os; os << year_month_day_last{year{2024}, month_day_last{February}};
  std::cout << os.str() << "\n";
  return 0; }
