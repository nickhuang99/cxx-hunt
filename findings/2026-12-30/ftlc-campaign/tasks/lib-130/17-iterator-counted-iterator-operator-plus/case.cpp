#include <iterator>
#include <cstdio>
int main(){ int a[]={10,20,30,40}; std::counted_iterator<int*> it{a,4};
  auto j = 2 + it; auto k = it + 3;
  std::printf("j=%d jc=%ld k=%d kc=%ld\n", *j, (long)j.count(), *k, (long)k.count()); }
