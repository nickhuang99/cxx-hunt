#include <iterator>
#include <vector>
#include <iostream>
int main() {
  std::vector<int> v{1, 2, 3};
  auto it = std::prev(v.end());
  auto it2 = std::prev(v.end(), 2);
  std::cout << *it << " " << *it2 << "\n";
  return (*it == 3 && *it2 == 2) ? 0 : 1;
}
