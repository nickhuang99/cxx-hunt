#include <iterator>
#include <cstdio>
int main(){ int a[2]{1,2}; std::const_iterator<int*> it(a);
  std::printf("%d %d\n", *it, (int)std::is_same_v<std::const_iterator<int*>, std::basic_const_iterator<int*>>); }
