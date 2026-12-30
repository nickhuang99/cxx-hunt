#include <forward_list>
#include <cstdio>
int main(){ std::forward_list<int> a{1,2}, b{7,8,9};
  swap(a, b);
  int n = 0; for (int x : a) n += x;
  printf("%d %d\n", n, (int)*a.begin()); }
