// std::erase / std::erase_if (std::forward_list) (C++20, [forward.list.erasure] / P1209R0)
// why: adds container-aware erase/erase_if free functions to forward_list so callers
//      do not hand-roll the remove+erase_after idiom; returns the removed count.
#include <forward_list>
#include <cstdio>
#include <vector>

template <class C> static void dump(const char* tag, const C& c) {
  std::printf("%s:", tag);
  for (const auto& v : c) std::printf(" %d", v);
  std::printf("\n");
}

int main() {
  std::forward_list<int> f{1, 2, 1, 3, 1, 4};
  auto n1 = std::erase(f, 1);           // remove every 1
  std::printf("erase1=%zu size=%zu\n", (size_t)n1, (size_t)std::distance(f.begin(), f.end()));
  dump("after_erase", f);

  auto n2 = std::erase(f, 99);          // value absent -> 0
  std::printf("erase99=%zu\n", (size_t)n2);

  auto n3 = std::erase_if(f, [](int v){ return v % 2 == 0; });   // drop 2,4
  std::printf("erase_if_even=%zu\n", (size_t)n3);
  dump("after_erase_if", f);

  auto n4 = std::erase_if(f, [](int){ return true; });  // all
  std::printf("erase_if_all=%zu empty=%d\n", (size_t)n4, (int)f.empty());
  auto n5 = std::erase(f, 5);           // empty container -> 0
  std::printf("empty_erase=%zu\n", (size_t)n5);

  // single element and all-equal input
  std::forward_list<int> g{7, 7, 7};
  auto n6 = std::erase(g, 7);
  std::printf("all_equal=%zu empty=%d\n", (size_t)n6, (int)g.empty());

  // erase_if count with no matches
  std::forward_list<int> h{1, 3, 5};
  std::printf("nomatch=%zu\n", (size_t)std::erase_if(h, [](int v){ return v == 2; }));
  // relative order of survivors preserved
  std::forward_list<int> k{5, 1, 4, 2, 3};
  std::erase_if(k, [](int v){ return v > 2; });
  dump("survivors", k);
  return 0;
}
