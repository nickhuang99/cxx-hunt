// time_point operator++/-- — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono/time_point/operator_inc_dec.html
#include <chrono>
#include <iostream>
int main(){ using namespace std::chrono;
  time_point<system_clock, seconds> tp{seconds{5}};
  auto a = ++tp; auto b = tp++; auto c = --tp; auto d = tp--;
  std::cout << a.time_since_epoch().count() << "|" << b.time_since_epoch().count() << "|"
            << c.time_since_epoch().count() << "|" << d.time_since_epoch().count() << "|" << tp.time_since_epoch().count() << "\n";
  return 0; }
