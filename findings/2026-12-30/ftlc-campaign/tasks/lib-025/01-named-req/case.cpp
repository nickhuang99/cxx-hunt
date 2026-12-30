#include <iterator>
#include <type_traits>
#include <cstdio>
int main(){ using T = int*;
  printf("%d %d %d\n",
    (int)std::is_same_v<std::iterator_traits<T>::iterator_category, std::random_access_iterator_tag>,
    (int)std::is_same_v<std::iterator_traits<T>::difference_type, std::ptrdiff_t>,
    (int)std::is_default_constructible_v<T>); }
