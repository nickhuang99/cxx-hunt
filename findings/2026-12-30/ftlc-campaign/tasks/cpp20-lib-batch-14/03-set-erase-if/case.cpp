#include <set>
#include <cstdio>
#include <type_traits>
// [associative.reqmts] erase_if(set&, pred) - P1209R0 consistent container erasure
int main() {
  std::set<int> s{1, 2, 3, 4, 5, 6};
  auto n = std::erase_if(s, [](int x) { return x % 2 == 0; });
  // boundary: predicate matches nothing / everything
  auto n0 = std::erase_if(s, [](int) { return false; });
  auto na = std::erase_if(s, [](int) { return true; });
  static_assert(std::is_same_v<decltype(n), std::set<int>::size_type>, "erase_if returns size_type");
  std::printf("%lu %zu %lu %lu %zu\n", (unsigned long)n, s.size(),
              (unsigned long)n0, (unsigned long)na, s.size());
  return 0;
}
