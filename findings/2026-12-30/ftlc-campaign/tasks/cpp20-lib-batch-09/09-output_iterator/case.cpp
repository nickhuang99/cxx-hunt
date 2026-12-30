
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

// output_iterator<Out,T>: input_or_output_iterator + indirectly_writable
#include <sstream>
int main(){
  std::printf("ptr_int=%d ptr_cchar=%d backins_int=%d backins_char=%d viter_int=%d ostream_it_int=%d\n",
    (int)std::output_iterator<int*, int>, (int)std::output_iterator<int*, const char*>,
    (int)std::output_iterator<std::back_insert_iterator<std::vector<int>>, int>,
    (int)std::output_iterator<std::back_insert_iterator<std::vector<int>>, const char*>,
    (int)std::output_iterator<std::vector<int>::iterator, int>,
    (int)std::output_iterator<std::ostream_iterator<int>, int>);
  static_assert(std::output_iterator<std::back_insert_iterator<std::vector<int>>, int>);
  static_assert(!std::output_iterator<int*, const char*>);
  return 0;
}
