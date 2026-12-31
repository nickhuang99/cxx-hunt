#include <iterator>
#include <cstdio>
int main(){ int a[]={10,20,30,40}; std::counted_iterator<int*> it{a+3,1};
  auto j = it - 2;
  std::printf("j=%d jc=%ld\n", *j, (long)j.count()); }
