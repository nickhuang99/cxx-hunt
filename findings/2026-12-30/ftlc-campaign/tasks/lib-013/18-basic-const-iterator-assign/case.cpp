#include <iterator>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{8, 9};
  auto it = std::make_const_iterator(v.begin());
  auto jt = it; ++jt;
  it = jt;
  printf("%d\n", *it); }
