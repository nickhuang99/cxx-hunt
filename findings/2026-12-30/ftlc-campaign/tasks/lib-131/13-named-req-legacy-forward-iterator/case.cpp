#include <iterator>
#include <type_traits>
#include <forward_list>
#include <cstdio>
int main(){ using I = std::forward_list<int>::iterator;
  std::printf("cat=%d fwd=%d\n", (int)std::is_same_v<std::iterator_traits<I>::iterator_category, std::forward_iterator_tag>,
    (int)std::is_same_v<std::iter_reference_t<I>, int&>); }
