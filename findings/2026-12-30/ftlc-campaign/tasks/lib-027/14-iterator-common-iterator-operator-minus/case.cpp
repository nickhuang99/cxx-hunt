#include <iterator>
#include <cstdio>
int main(){ int a[]{0,1,2,3,4};
  using CI = std::common_iterator<std::counted_iterator<int*>, std::default_sentinel_t>;
  CI b{std::counted_iterator{a, 5}}, m{std::counted_iterator{a+3, 2}}, e{std::default_sentinel};
  std::printf("d1=%ld d2=%ld\n", (long)(m - b), (long)(e - b)); }
