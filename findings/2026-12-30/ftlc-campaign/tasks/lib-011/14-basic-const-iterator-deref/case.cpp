#include <iterator>
#include <cstdio>
int main(){ int a[2] = {4,5};
  std::basic_const_iterator<int*> it(a);
  printf("%d %d\n", *it, it[1]); }
