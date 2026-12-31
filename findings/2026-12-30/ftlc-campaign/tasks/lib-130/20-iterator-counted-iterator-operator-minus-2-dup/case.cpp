#include <iterator>
#include <cstdio>
int main(){ int a[]={1,2,3,4,5,6}; std::counted_iterator<int*> it{a,4};
  auto d1 = it - std::default_sentinel; auto d2 = std::default_sentinel - it;
  std::printf("d1=%ld d2=%ld eq=%d\n", (long)d1, (long)d2, d1 + d2 == 0); }
