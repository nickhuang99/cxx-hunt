#include <iterator>
#include <type_traits>
#include <cstdio>
int main(){ using CI = std::common_iterator<std::counted_iterator<int*>, std::default_sentinel_t>;
  std::printf("ref=%d ptr=%d\n", (int)std::is_same_v<std::iterator_traits<CI>::reference, int&>,
    (int)std::is_same_v<std::iterator_traits<CI>::pointer, int*>); }
