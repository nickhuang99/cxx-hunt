#include <iterator>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{1,2,3};
  auto it = std::make_const_iterator(v.begin());
  printf("%d\n", *(1 + it)); }
