#include <iterator>
#include <cstdio>
int main(){ int a[3]{1,2,3}; std::basic_const_iterator<int*> it(a);
  std::printf("%d %d\n", *it, (int)std::is_same_v<decltype(*it), const int&>); }
