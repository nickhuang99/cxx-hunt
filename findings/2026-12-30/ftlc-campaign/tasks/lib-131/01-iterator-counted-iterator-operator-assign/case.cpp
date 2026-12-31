#include <iterator>
#include <cstdio>
int main(){ int a[]={1,2,3,4}; std::counted_iterator<int*> it{a,4};
  it = std::counted_iterator<int*>{a+2, 2};
  std::printf("v=%d c=%ld\n", *it, (long)it.count()); }
