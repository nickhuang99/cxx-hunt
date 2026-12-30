// elements_view::iterator operator* (C++20) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/ranges/elements_view/iterator/operator*.html (本地镜像缺页，按页面主题)
#include <ranges>
#include <tuple>
#include <cstdio>
int main(){ std::tuple<int,char> a[3] = {{7,'a'},{8,'b'},{9,'c'}};
  auto ev = std::views::elements<0>(a); auto it = ev.begin();
  int x = *it; int y = *(it + 1); printf("%d %d\n", x, y); return 0; }
