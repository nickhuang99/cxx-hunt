#include <iterator>
#include <cstdio>
int main(){ int a[]{1,2,3};
  using CI = std::common_iterator<std::counted_iterator<int*>, std::default_sentinel_t>;
  CI x{std::counted_iterator<int*>{a, 3}}, y{std::counted_iterator<int*>{a+2, 1}};
  std::ranges::iter_swap(x, y);
  std::printf("a=%d,%d,%d\n", a[0], a[1], a[2]); }
