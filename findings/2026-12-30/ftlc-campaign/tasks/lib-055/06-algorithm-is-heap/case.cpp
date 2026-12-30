#include <algorithm>
#include <vector>
#include <iostream>
int main() {
  std::vector<int> h{9, 5, 7, 1};
  bool a = std::is_heap(h.begin(), h.end(), std::greater<int>());
  bool b = std::is_heap(h.begin(), h.end());
  std::cout << a << b << "\n";
  return (a && !b) ? 0 : 1;
}
