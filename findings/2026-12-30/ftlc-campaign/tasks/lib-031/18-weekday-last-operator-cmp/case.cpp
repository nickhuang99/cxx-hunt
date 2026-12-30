// weekday_last operator cmp — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono/weekday_last/operator_cmp.html
#include <chrono>
#include <iostream>
int main(){ using namespace std::chrono;
  weekday_last a{weekday{3}}, b{weekday{3}}, c{weekday{5}};
  std::cout << (a == b) << (a != c) << "|" << (unsigned)a.weekday().c_encoding() << (unsigned)c.weekday().c_encoding() << "\n";
  return 0; }
