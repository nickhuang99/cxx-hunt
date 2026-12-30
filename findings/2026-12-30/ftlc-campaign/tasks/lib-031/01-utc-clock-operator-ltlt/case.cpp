// operator<<(utc_time) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono/utc_clock/operator_ltlt.html
#include <chrono>
#include <sstream>
#include <iostream>
int main(){ using namespace std::chrono;
  utc_seconds u = utc_clock::from_sys(sys_seconds{seconds{0}});
  std::ostringstream os; os << u;
  std::cout << os.str() << "\n";
  return 0; }
