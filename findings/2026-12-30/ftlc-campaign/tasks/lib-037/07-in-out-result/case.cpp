#include <algorithm>
#include <array>
#include <cstdio>
int main(){ std::array<int,3> a{3,1,2}, b{};
  auto r = std::ranges::copy(a, b.begin());
  printf("%d %ld\n", (int)std::is_same_v<decltype(r), std::ranges::in_out_result<decltype(a.begin()), decltype(b.begin())>>,
    (long)(r.out - b.begin())); }
