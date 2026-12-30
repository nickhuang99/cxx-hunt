// lazy_split_view::inner_iterator (C++20) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/ranges/lazy_split_view/inner_iterator.html
#include <ranges>
#include <string>
#include <cstdio>
int main(){ std::string s = "a,b,c"; auto sv = std::views::lazy_split(s, ',');
  int n=0; for (auto sub : sv) { auto it = sub.begin(); n += (int)*it; }
  printf("%d\n", n); return 0; }
