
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

// iter_* aliases for int*, vector<int>::iterator, const int*
#include <type_traits>
int main(){
  std::printf("val=%d diff=%d ref=%d rref=%d cref=%d cval=%d\n",
    (int)std::is_same_v<std::iter_value_t<int*>, int>,
    (int)std::is_same_v<std::iter_difference_t<int*>, std::ptrdiff_t>,
    (int)std::is_same_v<std::iter_reference_t<int*>, int&>,
    (int)std::is_same_v<std::iter_rvalue_reference_t<int*>, int&&>,
    (int)std::is_same_v<std::iter_common_reference_t<int*>, int&>,
    (int)std::is_same_v<std::iter_value_t<const int* const>, int>);
  static_assert(std::is_same_v<std::iter_value_t<int*>, int>);
  return 0;
}
