#include <algorithm>
#include <vector>
#include <iostream>
int main() {
  std::vector<int> v{1, 2, 3, 4, 5};
  auto it = std::partition_point(v.begin(), v.end(), [](int x){ return x < 4; });
  std::cout << (*it) << " " << (it - v.begin()) << "\n";
  return (*it == 4) ? 0 : 1;
}
