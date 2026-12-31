#include <iterator>
#include <type_traits>
#include <sstream>
#include <cstdio>
int main(){ using I = std::istreambuf_iterator<char>;
  std::printf("cat=%d in=%d\n", (int)std::is_same_v<std::iterator_traits<I>::iterator_category, std::input_iterator_tag>,
    (int)std::is_same_v<std::iter_value_t<I>, char>); }
