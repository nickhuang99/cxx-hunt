// std::erase_if (std::unordered_multiset) (C++20, [unord.erasure] / P1209R0)
// why: container-aware erase_if for unordered associative containers; returns the
//      number of erased elements, linear in size.
#include <unordered_set>
#include <cstdio>
#include <set>
#include <string>
#include <vector>
#include <algorithm>

int main() {
  std::unordered_multiset<int> s{1, 2, 2, 3, 4, 4, 5};
  auto n1 = std::erase_if(s, [](int v) { return v % 2 == 0; });
  std::printf("erase_even=%zu size=%zu\n", (size_t)n1, s.size());
  std::set<int> rest(s.begin(), s.end());
  std::printf("rest:"); for (int v : rest) std::printf(" %d", v); std::printf("\n");

  auto n2 = std::erase_if(s, [](int v) { return v == 1; });
  std::printf("erase1=%zu size=%zu\n", (size_t)n2, s.size());

  // no match -> 0, empty -> 0, all -> size
  std::printf("nomatch=%zu\n", (size_t)std::erase_if(s, [](int v){ return v > 100; }));
  auto n3 = std::erase_if(s, [](int){ return true; });
  std::printf("all=%zu empty=%d\n", (size_t)n3, (int)s.empty());
  std::printf("empty_again=%zu\n", (size_t)std::erase_if(s, [](int){ return true; }));

  // string elements
  std::unordered_multiset<std::string> ss{"a", "aa", "b", "aaa"};
  auto n4 = std::erase_if(ss, [](const std::string& x){ return x.size() >= 2; });
  std::printf("str_erased=%zu size=%zu\n", (size_t)n4, ss.size());
  std::vector<std::string> v(ss.begin(), ss.end());
  std::sort(v.begin(), v.end());
  std::printf("str_rest:"); for (auto& x : v) std::printf(" %s", x.c_str()); std::printf("\n");
  return 0;
}
