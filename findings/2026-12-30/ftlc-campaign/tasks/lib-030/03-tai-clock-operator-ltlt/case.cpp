// operator<<(tai_time) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono/tai_clock/operator_ltlt.html
#include <chrono>
#include <sstream>
#include <iostream>
int main(){ using namespace std::chrono;
  tai_seconds t = tai_clock::from_utc(utc_seconds{seconds{0}});
  std::ostringstream os; os << t;
  std::cout << os.str() << "\n";
  return 0; }
