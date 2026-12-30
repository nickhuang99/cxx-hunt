#include <functional>
#include <cstdio>
int main(){ std::copyable_function<int(int)> f = [](int x){ return x * 2; };
  auto g = f;
  printf("%d %d %d\n", f(3), g(4), (int)(bool)f); }
