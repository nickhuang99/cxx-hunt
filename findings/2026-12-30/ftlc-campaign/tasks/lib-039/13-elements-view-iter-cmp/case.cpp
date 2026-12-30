// elements_view::iterator comparison (C++20) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/ranges/elements_view/iterator/operator_cmp.html
#include <ranges>
#include <tuple>
#include <cstdio>
int main(){ std::tuple<int,char> a[4] = {{1,'a'},{2,'b'},{3,'c'},{4,'d'}};
  auto ev = std::views::elements<0>(a); auto b = ev.begin(), e = ev.end();
  printf("%d %d %d\n", (int)(b==ev.begin()), (int)(b!=e), (int)(b<e)); return 0; }
