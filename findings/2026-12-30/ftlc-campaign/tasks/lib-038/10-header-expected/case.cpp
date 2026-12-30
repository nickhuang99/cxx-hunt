#include <expected>
#include <cstdio>
int main(){ std::expected<int,int> e = 5;
  printf("%d %d\n", *e, (int)bool(e)); }
