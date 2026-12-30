#include <forward_list>
#include <cstdio>
int main(){ std::forward_list<int> f{1,2}; f.assign(3, 9);
  int n = 0; for (int x : f) n += x;
  printf("%d\n", n); }
