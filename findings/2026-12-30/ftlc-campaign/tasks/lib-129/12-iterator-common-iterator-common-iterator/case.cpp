#include <iterator>
#include <cstdio>
int main(){ int a[]{1,2,3};
  using CI = std::common_iterator<std::counted_iterator<int*>, std::default_sentinel_t>;
  CI i1{std::counted_iterator{a,3}}; CI i2{std::default_sentinel}; CI i3{i1};
  std::printf("v=%d eqsent=%d cp=%d\n", *i1, i2==CI{std::counted_iterator{a,0}}, *i3); }
