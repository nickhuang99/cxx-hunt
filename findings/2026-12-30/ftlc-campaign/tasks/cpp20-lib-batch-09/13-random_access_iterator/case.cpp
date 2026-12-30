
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

// random_access_iterator: vector yes; list/forward_list no; runtime use of ordered comparison
int main(){
  std::vector<int> v = {10,20,30};
  auto it = v.begin();
  bool lt = (it < it + 2), ge = (it + 2 >= it);
  std::printf("ptr=%d viter=%d lister=%d flister=%d lt=%d ge=%d v=%d d=%td\n",
    (int)std::random_access_iterator<int*>, (int)std::random_access_iterator<std::vector<int>::iterator>,
    (int)std::random_access_iterator<std::list<int>::iterator>,
    (int)std::random_access_iterator<std::forward_list<int>::iterator>,
    (int)lt, (int)ge, *(it + 2), (it + 2) - it);
  static_assert(std::random_access_iterator<std::vector<int>::iterator>);
  static_assert(!std::random_access_iterator<std::list<int>::iterator>);
  return 0;
}
