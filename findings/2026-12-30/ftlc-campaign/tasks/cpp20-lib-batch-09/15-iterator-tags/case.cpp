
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

// iterator_category tag hierarchy incl new C++20 contiguous_iterator_tag
#include <type_traits>
int main(){
  using namespace std;
  std::printf("c_ra=%d c_bid=%d c_fwd=%d c_in=%d c_out=%d | ra_bid=%d bid_fwd=%d fwd_in=%d | out_in=%d | same=%d\n",
    (int)std::is_base_of_v<random_access_iterator_tag, contiguous_iterator_tag>,
    (int)std::is_base_of_v<bidirectional_iterator_tag, contiguous_iterator_tag>,
    (int)std::is_base_of_v<forward_iterator_tag, contiguous_iterator_tag>,
    (int)std::is_base_of_v<input_iterator_tag, contiguous_iterator_tag>,
    (int)std::is_base_of_v<output_iterator_tag, contiguous_iterator_tag>,
    (int)std::is_base_of_v<bidirectional_iterator_tag, random_access_iterator_tag>,
    (int)std::is_base_of_v<forward_iterator_tag, bidirectional_iterator_tag>,
    (int)std::is_base_of_v<input_iterator_tag, forward_iterator_tag>,
    (int)std::is_base_of_v<input_iterator_tag, output_iterator_tag>,
    (int)std::is_same_v<std::iterator_traits<int*>::iterator_category, random_access_iterator_tag>);
  static_assert(std::is_base_of_v<random_access_iterator_tag, contiguous_iterator_tag>);
  static_assert(!std::is_base_of_v<input_iterator_tag, output_iterator_tag>);
  return 0;
}
