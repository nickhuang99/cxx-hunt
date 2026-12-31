#include <utility>
#include <iostream>
int main() {
  std::pair<int, int> a(1, 2), b(1, 3);
  std::cout << (a < b) << (a == b) << (a != b) << (a <= b) << "\n";
  return (a < b && !(a == b) && a != b && a <= b) ? 0 : 1;
}
