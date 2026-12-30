#include <algorithm>
#include <vector>
#include <iostream>
int main() {
  std::vector<int> v{1, 2, 3, 4, 5};
  auto p = std::partition(v.begin(), v.end(), [](int x){ return x < 4; });
  bool ok = std::is_partitioned(v.begin(), v.end(), [](int x){ return x < 4; });
  std::cout << ok << " " << (p - v.begin()) << "\n";
  return (ok && (p - v.begin()) == 3) ? 0 : 1;
}
