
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

// contiguous_iterator: int*, vector<int>::iterator yes; list/forward_list no; to_address data pointer
int main(){
  std::vector<int> v = {7,8,9};
  auto it = v.begin();
  std::printf("ptr=%d viter=%d cviter=%d lister=%d flister=%d sameptr=%d d=%td\n",
    (int)std::contiguous_iterator<int*>, (int)std::contiguous_iterator<std::vector<int>::iterator>,
    (int)std::contiguous_iterator<std::vector<int>::const_iterator>,
    (int)std::contiguous_iterator<std::list<int>::iterator>,
    (int)std::contiguous_iterator<std::forward_list<int>::iterator>,
    (int)(std::to_address(it) == v.data()), std::to_address(it + 2) - std::to_address(it));
  static_assert(std::contiguous_iterator<int*>);
  static_assert(!std::contiguous_iterator<std::list<int>::iterator>);
  return 0;
}
