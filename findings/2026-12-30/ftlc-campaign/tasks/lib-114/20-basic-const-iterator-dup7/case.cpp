#include <iterator>
#include <cstdio>
int main(){ int a[2]{5,6}; std::const_iterator<int*> ci(a);
  using C = std::common_type_t<std::const_iterator<int*>, std::const_iterator<int*>>;
  std::printf("%d %d\n", *ci, (int)std::is_same_v<C, std::const_iterator<int*>>); }
