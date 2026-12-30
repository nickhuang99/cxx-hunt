// operator<<(month_day) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono/month_day/operator_ltlt.html
#include <chrono>
#include <sstream>
#include <iostream>
int main(){ using namespace std::chrono;
  std::ostringstream os; os << month_day{March, day{15}} << "|" << month_day{January, day{1}};
  std::cout << os.str() << "\n";
  return 0; }
