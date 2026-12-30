#include <utility>
#include <iostream>
// named requirement Swappable
int main() {
  int a = 1, b = 2;
  using std::swap; swap(a, b);
  std::cout << (a == 2 && b == 1) << "\n";
  return (a == 2 && b == 1) ? 0 : 1;
}
