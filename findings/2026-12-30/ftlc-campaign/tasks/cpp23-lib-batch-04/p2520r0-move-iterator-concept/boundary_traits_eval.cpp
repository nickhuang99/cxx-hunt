#include <iterator>
#include <vector>
#include <type_traits>
#include <cstdio>
// boundary: iterator_traits<move_iterator<I>> is not required to expose iterator_concept ([iterator.traits] 4)
using MI = std::move_iterator<std::vector<int>::iterator>;
int main(){ std::printf("%d\n", (int)std::is_same_v<std::iterator_traits<MI>::iterator_concept, std::random_access_iterator_tag>); }
