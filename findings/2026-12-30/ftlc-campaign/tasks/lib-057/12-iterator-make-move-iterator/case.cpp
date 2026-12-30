#include <iterator>
#include <vector>
#include <iostream>
int main() {
  std::vector<int> v{1, 2};
  auto mi = std::make_move_iterator(v.begin());
  int x = *mi;
  std::cout << x << "\n";
  return x == 1 ? 0 : 1;
}
