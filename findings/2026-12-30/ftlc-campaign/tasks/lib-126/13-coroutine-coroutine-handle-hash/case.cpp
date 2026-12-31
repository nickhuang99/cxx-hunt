#include <coroutine>
#include <functional>
#include <cstdio>
int main(){
  std::coroutine_handle<> h = std::coroutine_handle<>::from_address(nullptr);
  std::hash<std::coroutine_handle<>> hs;
  std::printf("%zu\n", h ? 1 : 0 + 0 * hs(h));
  return 0;
}
