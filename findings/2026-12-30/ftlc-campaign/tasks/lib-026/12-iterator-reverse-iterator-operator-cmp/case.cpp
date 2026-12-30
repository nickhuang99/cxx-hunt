#include <iterator>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{1,2,3,4};
  std::reverse_iterator<std::vector<int>::iterator> r1(v.end()), r2(v.begin());
  std::printf("lt=%d ne=%d eq=%d le=%d\n", r1<r2, r1!=r2, r1==r1, r1<=r2); }
