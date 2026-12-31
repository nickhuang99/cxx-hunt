#include <forward_list>
#include <cstdio>
int main(){ std::forward_list<int> a{1,2,3}; std::forward_list<int> b(3, 5);
  std::printf("%d %d\n", a.front(), b.front()); }
