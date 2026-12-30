#include <iterator>
#include <vector>
using MI = std::move_iterator<std::vector<int>::iterator>;
static_assert(std::is_same_v<std::iterator_traits<MI>::iterator_concept, std::random_access_iterator_tag>);
int main(){}
