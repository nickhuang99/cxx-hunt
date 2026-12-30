#include <utility>
#include <cstdio>
int main(){ std::pair<int,int> a{1,2}, b{1,3}, c{1,2};
  printf("%d %d %d %d\n", (int)(a==c), (int)(a!=b), (int)(a<b), (int)((a<=>b) < 0)); }
