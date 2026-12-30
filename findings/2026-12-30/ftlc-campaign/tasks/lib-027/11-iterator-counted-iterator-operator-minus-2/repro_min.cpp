#include <cstdio>
#include <initializer_list>
#include <iterator>
int main(){ static constexpr auto v = {1,2,3,4,5,6};
  constexpr std::counted_iterator<std::initializer_list<int>::const_iterator> it{v.begin(), 4};
  constexpr auto d1 = it - std::default_sentinel; constexpr auto d2 = std::default_sentinel - it;
  static_assert(d1 == -4 && d2 == 4);
  std::printf("d1=%ld d2=%ld\n", (long)d1, (long)d2); }
