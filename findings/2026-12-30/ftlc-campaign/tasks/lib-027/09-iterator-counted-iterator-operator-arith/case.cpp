#include <iterator>
#include <cstdio>
int main(){ int a[]={1,2,3,4,5}; std::counted_iterator<int*> it{a,5};
  ++it; auto old = it++; --it; it += 2; it -= 1;
  std::printf("v=%d c=%ld old=%d\n", *it, (long)it.count(), *old); }
