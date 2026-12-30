#include <functional>
#include <cstdio>
int main(){ std::copyable_function<int()> a, b;
  printf("%d %d\n", (int)(a == nullptr), (int)(a == b)); }
