#include <iterator>
#include <vector>
#include <type_traits>
int main(){
  using CI = std::counted_iterator<std::vector<int>::iterator>;
  static_assert(std::is_same<std::iterator_traits<CI>::iterator_concept, std::random_access_iterator_tag>::value);
  return 0;
}
