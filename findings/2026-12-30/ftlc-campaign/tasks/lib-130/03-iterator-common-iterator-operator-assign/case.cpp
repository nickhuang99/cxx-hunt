#include <iterator>
#include <cstdio>
int main(){ int a[]{1,2,3};
  using CI = std::common_iterator<std::counted_iterator<int*>, std::default_sentinel_t>;
  CI x{std::counted_iterator{a,3}}; CI y{std::default_sentinel}; y = x;
  std::printf("eq=%d v=%d\n", y==x, *y); }
