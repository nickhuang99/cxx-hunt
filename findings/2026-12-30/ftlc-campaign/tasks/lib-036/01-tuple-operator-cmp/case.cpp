#include <tuple>
#include <cstdio>
int main(){ std::tuple<int,char> a{1,'x'}, b{1,'y'}, c{1,'x'};
  printf("%d %d %d %d\n", (int)(a==c), (int)(a!=b), (int)(a<b), (int)((a<=>b) < 0)); }
