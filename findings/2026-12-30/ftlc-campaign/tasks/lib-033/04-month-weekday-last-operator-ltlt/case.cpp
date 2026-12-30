// operator<<(month_weekday_last) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono/month_weekday_last/operator_ltlt.html
#include <chrono>
#include <sstream>
#include <iostream>
int main(){ using namespace std::chrono;
  std::ostringstream os; os << month_weekday_last{March, weekday_last{weekday{3}}};
  std::cout << os.str() << "\n";
  return 0; }
