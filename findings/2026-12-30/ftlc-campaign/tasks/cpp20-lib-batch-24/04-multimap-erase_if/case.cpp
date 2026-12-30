// std::erase_if (std::multimap) (C++20, [associative.erasure] / P1209R0)
// why: container-aware erase_if for associative containers; predicate receives the
//      value_type (const Key, T); returns the number of erased elements.
#include <map>
#include <cstdio>
#include <string>

int main() {
  std::multimap<int, char> mm{{1, 'a'}, {2, 'b'}, {1, 'c'}, {3, 'd'}, {2, 'e'}};
  auto n1 = std::erase_if(mm, [](const std::pair<const int, char>& p) { return p.first == 1; });
  std::printf("erase_key1=%zu size=%zu\n", (size_t)n1, mm.size());
  for (const auto& p : mm) std::printf(" %d:%c", p.first, p.second);
  std::printf("\n");

  auto n2 = std::erase_if(mm, [](const std::pair<const int, char>& p) { return p.second > 'c'; });
  std::printf("erase_val_gt_c=%zu size=%zu\n", (size_t)n2, mm.size());
  for (const auto& p : mm) std::printf(" %d:%c", p.first, p.second);
  std::printf("\n");

  auto n3 = std::erase_if(mm, [](const std::pair<const int, char>&) { return true; });
  std::printf("erase_all=%zu empty=%d\n", (size_t)n3, (int)mm.empty());
  auto n4 = std::erase_if(mm, [](const std::pair<const int, char>&) { return true; });
  std::printf("empty_again=%zu\n", (size_t)n4);  // 0

  // no match, and multimap with string keys (original insertion order of equivalent keys kept)
  std::multimap<std::string, int> sm{{"a", 1}, {"b", 2}, {"a", 3}, {"c", 4}};
  std::printf("nomatch=%zu\n", (size_t)std::erase_if(sm, [](const auto& p){ return p.first == "zz"; }));
  auto n5 = std::erase_if(sm, [](const auto& p){ return p.first == "a"; });
  std::printf("erase_a=%zu size=%zu", (size_t)n5, sm.size());
  for (const auto& p : sm) std::printf(" %s:%d", p.first.c_str(), p.second);
  std::printf("\n");
  return 0;
}
