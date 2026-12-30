#include <iterator>
#include <cstdio>
int main(){ int a[]={1,2,3}; std::counted_iterator<int*> it{a,2}; int sum=0;
  for(; it != std::default_sentinel; ++it) sum += *it;
  std::printf("sum=%d end=%d\n", sum, it==std::default_sentinel); }
