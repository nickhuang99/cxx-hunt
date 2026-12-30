#include <iterator>
#include <cstdio>
int main(){ int a[]={1,2,3,4}; std::counted_iterator<int*> it{a,3};
  auto d1 = it - std::default_sentinel; auto d2 = std::default_sentinel - it;
  std::printf("d1=%ld d2=%ld\n", (long)d1, (long)d2); }
