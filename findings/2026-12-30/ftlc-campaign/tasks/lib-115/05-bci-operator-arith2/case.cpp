#include <iterator>
#include <cstdio>
int main(){ int a[4]{1,2,3,4}; std::basic_const_iterator<int*> it(a);
  auto p = it + 3; std::printf("%d %ld\n", *p, (long)(p - it)); }
