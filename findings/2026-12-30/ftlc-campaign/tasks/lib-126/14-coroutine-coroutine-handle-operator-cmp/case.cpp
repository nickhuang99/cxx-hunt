#include <coroutine>
#include <cstdio>
int main(){
  std::coroutine_handle<> a = std::coroutine_handle<>::from_address(nullptr);
  std::coroutine_handle<> b = a;
  std::printf("%d %d\n", a == b ? 1 : 0, a != b ? 1 : 0);
  return 0;
}
