// operator<<(file_time) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono/file_clock/operator_ltlt.html
#include <chrono>
#include <sstream>
#include <iostream>
int main(){ using namespace std::chrono;
  file_clock::time_point f = file_clock::from_sys(sys_seconds{seconds{0}});
  std::ostringstream os; os << f;
  std::cout << os.str() << "\n";
  return 0; }
