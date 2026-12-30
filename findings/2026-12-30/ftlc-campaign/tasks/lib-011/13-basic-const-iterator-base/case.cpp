#include <iterator>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{1,2};
  auto ci = std::make_const_iterator(v.begin());
  printf("%d\n", *ci.base()); }
