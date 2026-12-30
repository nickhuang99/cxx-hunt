#include <iterator>
#include <cstdio>
int main(){ int a[]{1,2,3,4};
  using CI = std::common_iterator<std::counted_iterator<int*>, std::default_sentinel_t>;
  CI it{std::counted_iterator<int*>{a, 4}}; ++it; auto p = it++; ++it;
  std::printf("v=%d old=%d\n", *it, *p); }
