#include <iterator>
#include <cstdio>
int main(){ int a[2]{7,8}; auto ci = std::make_const_iterator(a);
  std::printf("%d %d\n", *ci, (int)(ci.base()==a+0)); }
