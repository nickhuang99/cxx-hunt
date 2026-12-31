#include <iterator>
#include <vector>
#include <type_traits>
int main(){
  using CI = std::common_iterator<std::vector<int>::iterator, std::vector<int>::iterator>;
  static_assert(std::is_same<std::incrementable_traits<CI>::difference_type, std::ptrdiff_t>::value);
  return 0;
}
