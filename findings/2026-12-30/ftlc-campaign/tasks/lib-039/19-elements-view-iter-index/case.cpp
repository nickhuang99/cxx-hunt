// elements_view::iterator operator[] (C++20) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/ranges/elements_view/iterator/operator_at.html
#include <ranges>
#include <tuple>
#include <cstdio>
int main(){ std::tuple<int,char> a[3] = {{7,'a'},{8,'b'},{9,'c'}};
  auto ev = std::views::elements<0>(a); auto it = ev.begin();
  printf("%d %d\n", it[0], it[2]); return 0; }
