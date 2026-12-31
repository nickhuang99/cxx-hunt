#include <iterator>
#include <cstdio>
int main(){ int a[5]{1,2,3,4,5}; std::basic_const_iterator<int*> b(a+1), e(a+4);
  std::printf("%ld %d\n", (long)(e - b), *(e - 2)); }
