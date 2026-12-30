#include <list>
#include <cstdio>
#include <string>
#include <type_traits>
// [list.erasure] std::erase / std::erase_if(list&) - P1115R3 / P1209R0
int main() {
  std::list<int> l{1, 2, 3, 2, 2};
  auto n = std::erase(l, 2);
  std::printf("erase=%lu size=%zu\n", (unsigned long)n, l.size());
  auto m = std::erase_if(l, [](int x) { return x > 1; });
  std::printf("erase_if=%lu size=%zu\n", (unsigned long)m, l.size());
  std::list<std::string> ls{"a", "bb", "c", "bb"};
  auto sn = std::erase(ls, "bb");
  std::printf("str_erase=%lu size=%zu\n", (unsigned long)sn, ls.size());
  auto sm = std::erase_if(ls, [](const std::string& s) { return s.size() == 1; });
  std::printf("str_erase_if=%lu size=%zu\n", (unsigned long)sm, ls.size());
  static_assert(std::is_same_v<decltype(n), std::list<int>::size_type>, "returns size_type");
  std::list<int> w{5, 6};
  auto miss = std::erase(w, 99);
  std::printf("miss=%lu size=%zu\n", (unsigned long)miss, w.size());
  return 0;
}
