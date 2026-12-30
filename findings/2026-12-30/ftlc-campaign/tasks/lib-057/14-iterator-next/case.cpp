#include <iterator>
#include <vector>
#include <iostream>
int main() {
  std::vector<int> v{1, 2, 3};
  auto it = std::next(v.begin());
  auto it2 = std::next(v.begin(), 2);
  std::cout << *it << " " << *it2 << "\n";
  return (*it == 2 && *it2 == 3) ? 0 : 1;
}
