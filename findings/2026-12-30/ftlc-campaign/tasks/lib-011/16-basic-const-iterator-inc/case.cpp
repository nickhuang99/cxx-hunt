#include <iterator>
#include <cstdio>
int main(){ int a[3] = {1,2,3};
  auto it = std::make_const_iterator(a);
  ++it; it++; --it;
  printf("%d\n", *it); }
