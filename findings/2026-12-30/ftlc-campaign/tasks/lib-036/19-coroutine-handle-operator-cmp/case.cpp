#include <coroutine>
#include <cstdio>
int main(){ std::coroutine_handle<> a, b;
  printf("%d %d %d\n", (int)(a==b), (int)(a!=b), (int)(a==nullptr)); }
