#include <iterator>
#include <cstdio>
int main(){ using C = std::common_type_t<std::basic_const_iterator<int*>, int*>;
  std::printf("%d\n", (int)std::is_same_v<C, std::basic_const_iterator<int*>>); }
