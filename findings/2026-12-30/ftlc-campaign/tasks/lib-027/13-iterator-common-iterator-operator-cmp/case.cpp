#include <iterator>
#include <cstdio>
int main(){ int a[]{0,1,2,3};
  using CI = std::common_iterator<std::counted_iterator<int*>, std::default_sentinel_t>;
  CI i1{std::counted_iterator{a + 0, 2}}, i2{std::counted_iterator{a + 1, 2}}, i3{std::counted_iterator{a + 0, 3}};
  CI e{std::default_sentinel};
  std::printf("ne=%d eq=%d eqe=%d\n", i1!=i2, i1==i3, e==CI{std::counted_iterator{a+0,0}}); }
