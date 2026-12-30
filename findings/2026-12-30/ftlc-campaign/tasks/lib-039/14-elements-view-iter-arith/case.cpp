// elements_view::iterator arithmetic (C++20) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/ranges/elements_view/iterator/operator_arith2.html
#include <ranges>
#include <tuple>
#include <cstdio>
int main(){ std::tuple<int,char> a[4] = {{1,'a'},{2,'b'},{3,'c'},{4,'d'}};
  auto ev = std::views::elements<0>(a); auto it = ev.begin();
  it += 2; int v = *it; auto it2 = it - 1; auto d = it + 1 - it;
  printf("%d %d %d\n", v, *it2, (int)d); return 0; }
