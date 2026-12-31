#include <iterator>
#include <type_traits>
#include <cstdio>
int main(){ using CI = std::common_iterator<std::counted_iterator<int*>, std::default_sentinel_t>;
  std::printf("value=%d diff=%d cat=%d\n",
    (int)std::is_same_v<std::iterator_traits<CI>::value_type, int>,
    (int)std::is_same_v<std::iterator_traits<CI>::difference_type, std::ptrdiff_t>,
    (int)std::is_same_v<std::iterator_traits<CI>::iterator_category, std::forward_iterator_tag>); }
