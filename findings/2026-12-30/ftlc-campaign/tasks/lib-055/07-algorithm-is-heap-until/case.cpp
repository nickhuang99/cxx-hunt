#include <algorithm>
#include <vector>
#include <iostream>
int main() {
  std::vector<int> h{9, 5, 7, 10};
  auto it = std::is_heap_until(h.begin(), h.end());
  std::cout << (it - h.begin()) << " " << *it << "\n";
  return (*it == 10) ? 0 : 1;
}
