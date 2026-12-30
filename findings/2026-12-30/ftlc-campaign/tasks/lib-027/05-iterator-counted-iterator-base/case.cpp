#include <iterator>
#include <cstdio>
int main(){ int a[]={1,2,3}; std::counted_iterator<int*> it{a+1, 2};
  std::printf("baseoff=%ld val=%d\n", (long)(it.base()-a), *it.base()); }
