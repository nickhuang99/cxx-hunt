#include <vector>
#include <cstdio>
#include <type_traits>
// [vector.erasure] std::erase / std::erase_if(vector&) - P1115R3 / P1209R0
int main() {
  std::vector<int> v{1, 2, 3, 2, 4, 2};
  auto n = std::erase(v, 2);
  auto m = std::erase_if(v, [](int x) { return x > 1; });
  std::vector<int> e;
  auto e1 = std::erase(e, 1), e2 = std::erase_if(e, [](int) { return true; });
  std::vector<bool> vb{true, false, true, false};
  auto bn = std::erase(vb, true);
  static_assert(std::is_same_v<decltype(n), std::vector<int>::size_type>, "returns size_type");
  static_assert(std::is_same_v<decltype(bn), std::vector<bool>::size_type>, "vector<bool> size_type");
  std::printf("%lu %lu %zu %lu %lu %lu %zu\n",
              (unsigned long)n, (unsigned long)m, v.size(),
              (unsigned long)e1, (unsigned long)e2, (unsigned long)bn, vb.size());
  std::vector<int> w{5, 6, 7};
  auto miss = std::erase(w, 99);
  std::printf("%lu %zu\n", (unsigned long)miss, w.size());
  return 0;
}
