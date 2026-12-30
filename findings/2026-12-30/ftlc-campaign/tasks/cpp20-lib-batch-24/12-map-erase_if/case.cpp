// std::erase_if (std::map) (C++20, [associative.erasure] / P1209R0)
// why: container-aware erase_if on map; predicate receives pair<const Key, T>;
//      returns the number of erased elements.
#include <map>
#include <cstdio>
#include <string>

int main() {
  std::map<int, std::string> m{{1, "a"}, {2, "b"}, {3, "c"}, {4, "d"}, {5, "e"}};
  auto n1 = std::erase_if(m, [](const auto& p) { return p.first % 2 == 0; });
  std::printf("erase_even_keys=%zu size=%zu\n", (size_t)n1, m.size());
  for (const auto& p : m) std::printf(" %d:%s", p.first, p.second.c_str()); std::printf("\n");

  auto n2 = std::erase_if(m, [](const auto& p) { return p.second == "c"; });
  std::printf("erase_val_c=%zu size=%zu\n", (size_t)n2, m.size());
  std::printf("nomatch=%zu\n", (size_t)std::erase_if(m, [](const auto& p){ return p.first == 99; }));
  auto n3 = std::erase_if(m, [](const auto&) { return true; });
  std::printf("all=%zu empty=%d\n", (size_t)n3, (int)m.empty());
  std::printf("empty_again=%zu\n", (size_t)std::erase_if(m, [](const auto&){ return true; }));

  std::map<std::string, int> sm{{"a", 1}, {"bb", 2}, {"ccc", 3}};
  auto n4 = std::erase_if(sm, [](const auto& p) { return p.first.size() > 1; });
  std::printf("str_erase=%zu size=%zu has_a=%d\n", (size_t)n4, sm.size(), sm.contains("a"));
  return 0;
}
