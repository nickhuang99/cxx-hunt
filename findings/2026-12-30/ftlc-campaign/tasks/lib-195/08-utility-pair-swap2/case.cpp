#include <utility>
#include <iostream>
int main() {
  std::pair<int, int> a(1, 2), b(3, 4);
  using std::swap;
  swap(a, b);
  std::cout << a.first << " " << b.first << "\n";
  return (a.first == 3 && b.first == 1) ? 0 : 1;
}
