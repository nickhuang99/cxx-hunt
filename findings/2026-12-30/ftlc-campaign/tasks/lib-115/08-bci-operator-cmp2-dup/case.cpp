#include <iterator>
#include <cstdio>
int main(){ int a[3]{1,2,3}; std::basic_const_iterator<int*> x(a+1);
  std::printf("%d %d\n", (int)(x < a+2), (int)(a+0 < x)); }
