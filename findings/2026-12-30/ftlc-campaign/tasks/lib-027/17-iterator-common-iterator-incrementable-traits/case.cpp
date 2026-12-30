#include <iterator>
#include <type_traits>
#include <cstdio>
int main(){ using CI = std::common_iterator<std::counted_iterator<long*>, std::default_sentinel_t>;
  std::printf("diff=%d size=%d\n", (int)std::is_same_v<std::incrementable_traits<CI>::difference_type, std::ptrdiff_t>,
    (int)std::is_same_v<std::incrementable_traits<CI>::difference_type, long>); }
