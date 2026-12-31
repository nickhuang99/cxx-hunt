#include <iterator>
#include <cstdio>
int main(){ int a[2]{1,2}; auto cs = std::make_const_sentinel(a+2);
  std::printf("%d\n", (int)std::is_same_v<decltype(cs), std::const_iterator<int*>>); }
