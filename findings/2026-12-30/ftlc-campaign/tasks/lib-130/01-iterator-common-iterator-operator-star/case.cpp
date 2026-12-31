#include <iterator>
#include <cstdio>
int main(){ int a[]{1,2,3};
  using CI = std::common_iterator<std::counted_iterator<int*>, std::default_sentinel_t>;
  CI it{std::counted_iterator<int*>{a, 1}}; *it = 7; std::iter_reference_t<CI> r = *it;
  std::printf("r=%d a0=%d\n", r, a[0]); }
