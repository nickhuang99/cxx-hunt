// weekday operator cmp — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono/weekday/operator_cmp.html
#include <chrono>
#include <iostream>
int main(){ using namespace std::chrono;
  weekday a{3}, b{3}, c{5};
  std::cout << (a == b) << (a != c) << (a == c) << "|" << (unsigned)a.c_encoding() << (unsigned)c.c_encoding() << "\n";
  return 0; }
