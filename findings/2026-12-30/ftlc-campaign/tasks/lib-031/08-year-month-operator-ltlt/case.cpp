// operator<<(year_month) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono/year_month/operator_ltlt.html
#include <chrono>
#include <sstream>
#include <iostream>
int main(){ using namespace std::chrono;
  std::ostringstream os; os << year_month{year{2024}, March} << "|" << year_month{year{7}, December};
  std::cout << os.str() << "\n";
  return 0; }
