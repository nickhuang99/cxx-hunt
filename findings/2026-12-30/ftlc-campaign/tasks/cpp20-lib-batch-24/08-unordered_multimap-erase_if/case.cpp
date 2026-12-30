// std::erase_if (std::unordered_multimap) (C++20, [unord.erasure] / P1209R0)
// why: container-aware erase_if for unordered_multimap; predicate takes the
//      value_type pair<const Key, T>; returns the removed count.
#include <unordered_map>
#include <string>
#include <cstdio>
#include <vector>
#include <algorithm>

int main() {
  std::unordered_multimap<int, char> mm{{1, 'a'}, {1, 'b'}, {2, 'c'}, {3, 'd'}, {3, 'e'}};
  auto n1 = std::erase_if(mm, [](const std::pair<const int, char>& p) { return p.first == 1; });
  std::printf("erase_key1=%zu size=%zu\n", (size_t)n1, mm.size());
  std::vector<std::pair<int, char>> v(mm.begin(), mm.end());
  std::sort(v.begin(), v.end());
  std::printf("rest:"); for (auto& p : v) std::printf(" %d:%c", p.first, p.second); std::printf("\n");

  auto n2 = std::erase_if(mm, [](const auto& p) { return p.second == 'e'; });
  std::printf("erase_val_e=%zu size=%zu\n", (size_t)n2, mm.size());

  std::printf("nomatch=%zu\n", (size_t)std::erase_if(mm, [](const auto& p){ return p.first == 42; }));
  auto n3 = std::erase_if(mm, [](const auto&) { return true; });
  std::printf("all=%zu empty=%d\n", (size_t)n3, (int)mm.empty());
  std::printf("empty_again=%zu\n", (size_t)std::erase_if(mm, [](const auto&){ return true; }));

  // string keys
  std::unordered_multimap<std::string, int> sm{{"aa", 1}, {"bb", 2}, {"aa", 3}};
  auto n4 = std::erase_if(sm, [](const auto& p) { return p.first == "aa"; });
  std::printf("str_erase=%zu size=%zu has_aa=%d has_bb=%d\n", (size_t)n4, sm.size(), sm.contains("aa"), sm.contains("bb"));
  return 0;
}
