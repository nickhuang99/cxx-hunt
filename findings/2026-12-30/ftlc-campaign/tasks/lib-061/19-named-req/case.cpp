#include <utility>
#include <iostream>
#include <vector>
#include <algorithm>
// named requirement: Swappable / ValueSwappable
int main() {
  int a = 1, b = 2;
  using std::swap; swap(a, b);
  std::cout << (a == 2 && b == 1) << "\n";
  return (a == 2 && b == 1) ? 0 : 1;
}
