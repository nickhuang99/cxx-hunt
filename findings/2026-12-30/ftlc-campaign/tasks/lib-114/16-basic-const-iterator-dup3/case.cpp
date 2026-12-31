#include <iterator>
#include <cstdio>
int main(){ int a[3]{1,2,3}; int* p = a; std::basic_const_iterator<int*> it(a+1);
  std::printf("%d %d %d\n", (int)(it == p+1), (int)(p+1 == it), (int)(it != p)); }
