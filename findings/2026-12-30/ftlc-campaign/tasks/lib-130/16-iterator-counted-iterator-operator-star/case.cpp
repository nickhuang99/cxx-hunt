#include <iterator>
#include <cstdio>
int main(){ int a[]={5,6,7}; std::counted_iterator<int*> it{a+2, 1};
  *it = 9; const std::counted_iterator<int*> cit{a+1, 2};
  std::printf("v=%d const=%d c=%ld\n", a[2], *cit, (long)cit.count()); }
