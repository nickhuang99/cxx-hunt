#include <iterator>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{1,2,3};
  std::basic_const_iterator<std::vector<int>::iterator> it(v.begin());
  printf("%d\n", *it); }
