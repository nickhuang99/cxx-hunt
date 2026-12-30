#include <iterator>
#include <type_traits>
#include <vector>
#include <cstdio>
int main(){ using CI = std::counted_iterator<std::vector<int>::iterator>;
  std::printf("cat=%d ra=%d rai=%d\n",
    (int)std::is_same_v<std::iterator_traits<CI>::iterator_category, std::random_access_iterator_tag>,
    (int)std::random_access_iterator<CI>,
    (int)std::random_access_iterator<std::counted_iterator<int*>>); }
