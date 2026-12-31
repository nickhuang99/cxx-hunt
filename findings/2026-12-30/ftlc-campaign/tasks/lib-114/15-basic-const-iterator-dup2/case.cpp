#include <iterator>
#include <cstdio>
int main(){ int a[3]{1,2,3}; std::basic_const_iterator<int*> it(a);
  ++it; std::printf("%d %d\n", *it, it[1]); }
