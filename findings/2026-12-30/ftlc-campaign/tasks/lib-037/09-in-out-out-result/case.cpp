#include <algorithm>
#include <array>
#include <cstdio>
int main(){ std::array<int,4> a{1,2,1,2}, o1{}, o2{};
  auto r = std::ranges::partition_copy(a, o1.begin(), o2.begin(), [](int x){ return x == 1; });
  printf("%d %ld %ld\n", (int)std::is_same_v<std::ranges::in_out_out_result<decltype(a.begin()), decltype(o1.begin()), decltype(o2.begin())>, decltype(r)>,
    (long)(r.out1 - o1.begin()), (long)(r.out2 - o2.begin())); }
