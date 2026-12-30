#include <algorithm>
#include <array>
#include <cstdio>
int main(){ std::array<int,3> a{1,2,3}, b{2,4,6}, c{};
  auto r = std::ranges::set_union(a, b, c.begin());
  printf("%d %ld\n", (int)std::is_same_v<decltype(r), std::ranges::in_in_out_result<decltype(a.begin()), decltype(b.begin()), decltype(c.begin())>>,
    (long)(r.out - c.begin())); }
