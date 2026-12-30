#include <iterator>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{1};
  std::const_sentinel<std::vector<int>::iterator> s = v.end();
  printf("%d\n", (int)(s == v.end())); }
