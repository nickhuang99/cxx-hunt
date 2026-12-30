#include <coroutine>
#include <cstdio>
#include <functional>
int main(){
  std::coroutine_handle<> h;
  std::hash<std::coroutine_handle<>> hh; size_t v = hh(h);
  printf("%d %d\n", (int)(v == hh(std::coroutine_handle<>{})), (int)(h == nullptr)); }
