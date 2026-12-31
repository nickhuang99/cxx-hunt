#include <iterator>
#include <cstdio>
int main(){ int a[4]{1,2,3,4}; std::basic_const_iterator<int*> it(a+1);
  std::printf("%d %d\n", *(2 + it), *(it - 1)); }
