#include <iterator>
#include <vector>
#include <type_traits>
int main(){
  using CI = std::common_iterator<std::vector<int>::iterator, std::vector<int>::iterator>;
  static_assert(std::is_same<std::iterator_traits<CI>::iterator_category, std::forward_iterator_tag>::value);
  return 0;
}
