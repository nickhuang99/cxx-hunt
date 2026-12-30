// operator<<(sys_time) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono/system_clock/operator_ltlt.html
#include <chrono>
#include <sstream>
#include <iostream>
int main(){ using namespace std::chrono;
  sys_seconds t{seconds{0}};
  std::ostringstream os; os << t;
  std::cout << os.str() << "\n";
  return 0; }
