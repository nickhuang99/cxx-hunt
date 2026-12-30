#include <iterator>
#include <type_traits>
#include <cstdio>
int main(){ using CI = std::common_iterator<std::counted_iterator<int*>, std::default_sentinel_t>;
  using IT = std::incrementable_traits<CI>;
  std::printf("diff=%d long=%d\n", (int)std::is_same_v<IT::difference_type, std::ptrdiff_t>,
    (int)std::is_same_v<IT::difference_type, long>); }
