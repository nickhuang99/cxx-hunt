// operator<<(month_weekday) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono/month_weekday/operator_ltlt.html
#include <chrono>
#include <sstream>
#include <iostream>
int main(){ using namespace std::chrono;
  month_weekday mw{March, weekday_indexed{Monday, 2}};
  std::ostringstream os; os << mw;
  std::cout << os.str() << "\n";
  return 0; }
