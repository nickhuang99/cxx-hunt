// cpp23-lib-batch-18 / stack::push_range  [P1206R7]
#include <stack>
#include <vector>
#include <list>
#include <deque>
#include <ranges>
#include <type_traits>
#include <cstdio>
#include <algorithm>
template <class Adaptor>
void dump(const char* tag, const Adaptor& a) {
  struct H : Adaptor { const auto& container() const { return this->c; } };
  std::printf("%s:", tag);
  for (const auto& e : static_cast<const H&>(a).container()) std::printf(" %d", e);
  std::printf("\n");
}
int main() {
  std::stack<int> s;
  const auto rg = {1, 3, 2, 4};
  static_assert(std::is_same_v<decltype(s.push_range(rg)), void>);
  s.push_range(rg);
  dump("ilist", s);
  std::printf("top=%d size=%zu\n", s.top(), s.size());
  std::vector<int> v{9, 8};
  s.push_range(v);                 // container is deque<int> -> ranges::copy path
  dump("vec", s);
  std::stack<int, std::vector<int>> sv;
  std::vector<int> v2{5,6};
  sv.push_range(v2);               // vector has append_range
  sv.push_range(std::vector<int>{});
  auto tv = std::views::iota(1,4) | std::views::transform([](int x){ return x*10; });
  sv.push_range(tv);
  dump("vecstack", sv);
  std::printf("svtop=%d svsize=%zu\n", sv.top(), sv.size());
}
