// operator<<(year_month_weekday) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono/year_month_weekday/operator_ltlt.html
#include <chrono>
#include <sstream>
#include <iostream>
int main(){ using namespace std::chrono;
  std::ostringstream os; os << year_month_weekday{year{2024}, March, weekday_indexed{Wednesday, 2}};
  std::cout << os.str() << "\n";
  return 0; }
