// leap_second operator cmp — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono/leap_second/operator_cmp.html
#include <chrono>
#include <iostream>
int main(){ using namespace std::chrono;
  const auto& ls = get_tzdb().leap_seconds;
  leap_second a = ls[0], b = ls[0], c = ls[1];
  std::cout << ls.size() << "|" << (a == b) << (a != c) << "|" << (a <=> c < 0) << (a < c) << "\n";
  return 0; }
