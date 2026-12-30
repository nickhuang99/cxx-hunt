#include <algorithm>
#include <vector>
#include <iostream>
int main() {
  std::vector<int> v{1, 3, 5, 4};
  auto it = std::is_sorted_until(v.begin(), v.end());
  std::cout << (it - v.begin()) << " " << *it << "\n";
  return ((it - v.begin()) == 3) ? 0 : 1;
}
