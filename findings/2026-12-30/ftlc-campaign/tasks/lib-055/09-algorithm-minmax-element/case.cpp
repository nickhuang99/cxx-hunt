#include <algorithm>
#include <vector>
#include <iostream>
int main() {
  std::vector<int> v{3, 1, 4, 1, 5};
  auto p = std::minmax_element(v.begin(), v.end());
  std::cout << *p.first << " " << *p.second << "\n";
  return (*p.first == 1 && *p.second == 5) ? 0 : 1;
}
