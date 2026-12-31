#include <iterator>
#include <type_traits>
#include <cstdio>
int main(){ using CI = std::counted_iterator<int*>;
  std::printf("value=%d diff=%d ptr=%d\n",
    (int)std::is_same_v<std::iterator_traits<CI>::value_type, int>,
    (int)std::is_same_v<std::iterator_traits<CI>::difference_type, std::ptrdiff_t>,
    (int)std::is_same_v<std::iterator_traits<CI>::pointer, int*>); }
