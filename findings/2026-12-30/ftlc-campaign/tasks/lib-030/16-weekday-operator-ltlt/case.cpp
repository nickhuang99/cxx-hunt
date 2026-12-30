// operator<<(weekday) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono/weekday/operator_ltlt.html
#include <chrono>
#include <sstream>
#include <iostream>
int main(){ using namespace std::chrono;
  std::ostringstream os; os << weekday{0} << "|" << weekday{3} << "|" << weekday{6};
  std::cout << os.str() << "\n";
  return 0; }
