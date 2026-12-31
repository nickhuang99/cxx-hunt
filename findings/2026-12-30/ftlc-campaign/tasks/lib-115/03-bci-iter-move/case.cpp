#include <iterator>
#include <cstdio>
int main(){ int a[2]{1,2}; std::basic_const_iterator<int*> it(a);
  std::printf("%d\n", std::ranges::iter_move(it)); }
