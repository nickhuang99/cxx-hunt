// duration operator cmp — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono/duration/operator_cmp.html
#include <chrono>
#include <iostream>
int main(){ using namespace std::chrono;
  seconds s{60}; minutes m{1}; milliseconds ms{59999};
  std::cout << (s == m) << (ms < m) << (s > ms) << (m <= s) << "|" << ((s <=> m) == 0) << "\n";
  return 0; }
