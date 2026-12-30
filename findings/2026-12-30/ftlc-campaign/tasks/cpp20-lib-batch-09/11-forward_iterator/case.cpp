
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

// forward_iterator: int*, vector/list/forward_list iterator yes; istream_iterator & back_insert_iterator no
#include <sstream>
int main(){
  std::istringstream ss("1 2");
  std::printf("ptr=%d viter=%d lister=%d flister=%d istream_it=%d backins=%d\n",
    (int)std::forward_iterator<int*>, (int)std::forward_iterator<std::vector<int>::iterator>,
    (int)std::forward_iterator<std::list<int>::iterator>,
    (int)std::forward_iterator<std::forward_list<int>::iterator>,
    (int)std::forward_iterator<std::istream_iterator<int>>,
    (int)std::forward_iterator<std::back_insert_iterator<std::vector<int>>>);
  static_assert(std::forward_iterator<int*>);
  static_assert(!std::forward_iterator<std::istream_iterator<int>>);
  return 0;
}
