#include <set>
#include <cstdio>
#include <type_traits>
// [associative.reqmts] erase_if(multiset&, pred) - P1209R0
int main() {
  std::multiset<int> m{1, 1, 2, 2, 3, 3, 3};
  auto n = std::erase_if(m, [](int x) { return x == 2; });   // removes ALL duplicates of the value
  auto n0 = std::erase_if(m, [](int) { return false; });
  auto na = std::erase_if(m, [](int) { return true; });
  static_assert(std::is_same_v<decltype(n), std::multiset<int>::size_type>, "returns size_type");
  std::printf("%lu %zu %lu %lu %zu\n", (unsigned long)n, m.size(), (unsigned long)n0, (unsigned long)na, m.size());
  return 0;
}
