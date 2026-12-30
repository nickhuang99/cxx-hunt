#include <vector>
int main() {
  // [vector.erasure] erase_if predicate must be callable with the element type; a wrong signature is rejected
  std::vector<int> v{1, 2, 3};
  auto n = std::erase_if(v, [](int x, int y) { return x < y; });
  (void)n;
  return 0;
}
