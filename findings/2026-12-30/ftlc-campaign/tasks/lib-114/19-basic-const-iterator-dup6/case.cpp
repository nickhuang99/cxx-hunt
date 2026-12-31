#include <iterator>
#include <cstdio>
int main(){ int a[4]{1,2,3,4}; std::basic_const_iterator<int*> b(a), e(a+4);
  std::printf("%ld %d\n", (long)(e - b), *(b + 2)); }
