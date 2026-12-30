#include <iterator>
#include <cstdio>
int main(){ int a[]{1,2,3};
  using CI = std::common_iterator<std::counted_iterator<int*>, std::default_sentinel_t>;
  CI i{std::counted_iterator{a,3}}; i = std::counted_iterator{a+1, 2};
  std::printf("v=%d", *i); i = std::default_sentinel; std::printf(" end=%d\n", i==CI{std::default_sentinel}); }
