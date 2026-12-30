// operator<<(year_month_day) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono/year_month_day/operator_ltlt.html
#include <chrono>
#include <sstream>
#include <iostream>
int main(){ using namespace std::chrono;
  std::ostringstream os; os << year_month_day{year{2024}, March, day{15}} << "|" << year_month_day{year{2023}, December, day{31}};
  std::cout << os.str() << "\n";
  return 0; }
