#include <functional>
#include <cstdio>
int twice(int x){ return 2 * x; }
int main(){ int k = 3;
  std::function_ref<int(int)> f = twice;
  std::function_ref<int(int)> g = [k](int x){ return x + k; };
  printf("%d %d\n", f(4), g(4)); }
