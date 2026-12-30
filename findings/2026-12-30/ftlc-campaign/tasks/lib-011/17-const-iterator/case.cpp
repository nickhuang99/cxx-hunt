#include <iterator>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{9};
  std::const_iterator<std::vector<int>::iterator> it = v.begin();
  printf("%d\n", *it); }
