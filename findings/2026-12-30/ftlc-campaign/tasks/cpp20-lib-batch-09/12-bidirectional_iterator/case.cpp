
#include <iterator>
#include <concepts>
#include <type_traits>
#include <cstdio>
#include <cstddef>
#include <vector>
#include <list>
#include <forward_list>
#include <string>
#include <iterator>

// bidirectional_iterator: list yes; forward_list no; vector/int* yes
int main(){
  std::printf("ptr=%d viter=%d lister=%d flister=%d\n",
    (int)std::bidirectional_iterator<int*>, (int)std::bidirectional_iterator<std::vector<int>::iterator>,
    (int)std::bidirectional_iterator<std::list<int>::iterator>,
    (int)std::bidirectional_iterator<std::forward_list<int>::iterator>);
  static_assert(std::bidirectional_iterator<std::list<int>::iterator>);
  static_assert(!std::bidirectional_iterator<std::forward_list<int>::iterator>);
  return 0;
}
