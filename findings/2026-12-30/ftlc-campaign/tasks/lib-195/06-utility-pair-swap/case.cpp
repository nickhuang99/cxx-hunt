#include <utility>
#include <iostream>
int main() {
  std::pair<int, int> a(1, 2), b(3, 4);
  a.swap(b);
  std::cout << a.first << a.second << b.first << b.second << "\n";
  return (a.first == 3 && b.first == 1) ? 0 : 1;
}
