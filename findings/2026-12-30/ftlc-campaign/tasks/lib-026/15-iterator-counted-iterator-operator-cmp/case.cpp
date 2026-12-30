#include <iterator>
#include <cstdio>
int main(){ int a[]={1,2,3,4}; using CI = std::counted_iterator<int*>;
  CI x{a,4}, y{a,4}, z{a+1,4};
  std::printf("eq=%d ne=%d lt=%d gt=%d\n", x==y, x!=z, x<z, z>x); }
