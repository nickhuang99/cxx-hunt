#include <algorithm>
#include <array>
#include <cstdio>
int main(){ std::array<int,3> a{1,2,3}, b{1,2,4};
  auto r = std::ranges::mismatch(a, b);
  printf("%d %ld\n", (int)std::is_same_v<decltype(r), std::ranges::in_in_result<decltype(a.begin()), decltype(b.begin())>>,
    (long)(r.in1 - a.begin())); }
