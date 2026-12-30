// operator<<(month) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono/month/operator_ltlt.html
#include <chrono>
#include <sstream>
#include <iostream>
int main(){ using namespace std::chrono;
  std::ostringstream os; os << month{1} << "|" << month{3} << "|" << month{12};
  std::cout << os.str() << "\n";
  return 0; }
