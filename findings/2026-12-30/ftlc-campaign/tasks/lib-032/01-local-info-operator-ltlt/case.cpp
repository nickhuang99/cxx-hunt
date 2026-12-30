// operator<<(local_info) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono/local_info/operator_ltlt.html
#include <chrono>
#include <sstream>
#include <iostream>
int main(){ using namespace std::chrono;
  sys_seconds b = sys_seconds{seconds{0}};
  sys_info si{b, b + seconds{3600}, minutes{60}, minutes{0}, "GMT"};
  local_info li{local_info::unique, si, si};
  std::ostringstream os; os << li;
  std::cout << os.str() << "\n";
  return 0; }
