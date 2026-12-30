#include <iterator>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{8};
  std::basic_const_iterator<std::vector<int>::iterator> it(v.begin());
  it = v.end();
  printf("%d\n", (int)(it == std::make_const_iterator(v.end()))); }
