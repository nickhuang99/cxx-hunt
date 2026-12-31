#include <functional>
#include <iostream>
int main() {
  std::hash<double> hd;
  std::hash<long> hl;
  std::cout << (hd(1.5) == hd(1.5)) << " " << (hl(7L) == hl(7L)) << "\n";
  return (hd(1.5) == hd(1.5) && hl(7L) == hl(7L)) ? 0 : 1;
}
