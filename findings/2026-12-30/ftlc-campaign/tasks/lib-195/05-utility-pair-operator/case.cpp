#include <utility>
#include <iostream>
int main() {
  std::pair<int, int> a(1, 2), b;
  b = a;
  std::pair<int, int> c;
  c = std::make_pair(5, 6);
  std::cout << b.first << b.second << c.first << c.second << "\n";
  return (b == a && c.first == 5) ? 0 : 1;
}
