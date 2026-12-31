#include <iterator>
#include <type_traits>
#include <vector>
#include <cstdio>
int main(){ using I = std::vector<int>::iterator;
  std::printf("it=%d traits=%d deref=%d\n", (int)std::is_same_v<std::iterator_traits<I>::value_type, int>,
    (int)std::is_same_v<std::iterator_traits<I>::difference_type, std::ptrdiff_t>, 1); }
