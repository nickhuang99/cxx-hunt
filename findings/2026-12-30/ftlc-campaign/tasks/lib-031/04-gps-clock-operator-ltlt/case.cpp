// operator<<(gps_time) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono/gps_clock/operator_ltlt.html
#include <chrono>
#include <sstream>
#include <iostream>
int main(){ using namespace std::chrono;
  gps_seconds g = gps_clock::from_utc(utc_seconds{seconds{0}});
  std::ostringstream os; os << g;
  std::cout << os.str() << "\n";
  return 0; }
