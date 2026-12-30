// weekday_indexed operator cmp — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono/weekday_indexed/operator_cmp.html
#include <chrono>
#include <iostream>
int main(){ using namespace std::chrono;
  weekday_indexed a{weekday{3}, 2}, b{weekday{3}, 2}, c{weekday{3}, 1};
  std::cout << (a == b) << (a != c) << "|" << (a.weekday() == c.weekday()) << (a.index() > c.index()) << "\n";
  return 0; }
