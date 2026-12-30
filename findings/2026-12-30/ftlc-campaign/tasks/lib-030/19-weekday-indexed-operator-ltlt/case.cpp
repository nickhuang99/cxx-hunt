// operator<<(weekday_indexed) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono/weekday_indexed/operator_ltlt.html
#include <chrono>
#include <sstream>
#include <iostream>
int main(){ using namespace std::chrono;
  std::ostringstream os; os << weekday_indexed{weekday{3}, 2} << "|" << weekday_indexed{weekday{0}, 5};
  std::cout << os.str() << "\n";
  return 0; }
