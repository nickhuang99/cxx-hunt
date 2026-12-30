// operator<<(local_time) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono/local_t/operator_ltlt.html
#include <chrono>
#include <sstream>
#include <iostream>
int main(){ using namespace std::chrono;
  local_seconds lt{seconds{3725}};
  std::ostringstream os; os << lt;
  std::cout << os.str() << "\n";
  return 0; }
