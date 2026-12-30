#include <functional>
#include <cstdio>
int main(){ std::identity id;
  int x = 42; int& r = id(x);
  printf("%d %d\n", r, (int)id(7)); }
