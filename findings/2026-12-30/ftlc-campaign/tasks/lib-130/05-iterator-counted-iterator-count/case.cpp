#include <iterator>
#include <cstdio>
int main(){ int a[]={1,2,3}; std::counted_iterator<int*> it{a,3};
  std::printf("c0=%ld", (long)it.count()); ++it; std::printf(" c1=%ld", (long)it.count()); ++it;
  std::printf(" c2=%ld\n", (long)it.count()); }
