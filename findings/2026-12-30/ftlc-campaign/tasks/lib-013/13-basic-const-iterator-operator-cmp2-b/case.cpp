#include <iterator>
#include <cstdio>
int main(){ int a[2] = {1,2};
  auto x = std::make_const_iterator(a), y = std::make_const_iterator(a + 1);
  printf("%d\n", (int)((x <=> y) < 0)); }
