// elements_view::sentinel operator- (C++20) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/ranges/elements_view/sentinel/operator-.html
#include <ranges>
#include <tuple>
#include <cstdio>
int main(){ std::tuple<int,char> a[5] = {{1,'a'},{2,'b'},{3,'c'},{4,'d'},{5,'e'}};
  auto ev = std::views::elements<0>(a); auto it = ev.begin();
  printf("%ld %ld\n", (long)(ev.end() - it), (long)(ev.end() - (it + 2))); return 0; }
