#include <iterator>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{1,2,3};
  auto a = std::make_const_iterator(v.begin()), b = std::make_const_iterator(v.end());
  printf("%td\n", b - a); }
