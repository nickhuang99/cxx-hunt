// operator<<(hh_mm_ss) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono/hh_mm_ss/operator_ltlt.html
#include <chrono>
#include <sstream>
#include <iostream>
int main(){ using namespace std::chrono;
  std::ostringstream os; os << hh_mm_ss<seconds>{seconds{3725}} << "|" << hh_mm_ss<seconds>{seconds{0}};
  std::cout << os.str() << "\n";
  return 0; }
