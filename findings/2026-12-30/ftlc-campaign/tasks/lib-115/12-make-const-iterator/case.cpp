#include <iterator>
#include <cstdio>
int main(){ int a[2]{1,2}; auto ci = std::make_const_iterator(a);
  std::printf("%d %d\n", *ci, (int)std::is_same_v<decltype(ci), std::const_iterator<int*>>); }
