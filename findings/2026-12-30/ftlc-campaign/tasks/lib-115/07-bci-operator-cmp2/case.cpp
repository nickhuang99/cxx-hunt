#include <iterator>
#include <cstdio>
int main(){ int a[3]{1,2,3}; std::basic_const_iterator<int*> x(a), y(a+2);
  std::printf("%d %d %d %d\n", (int)(x<y), (int)(x<=y), (int)(y>x), (int)(y>=x)); }
