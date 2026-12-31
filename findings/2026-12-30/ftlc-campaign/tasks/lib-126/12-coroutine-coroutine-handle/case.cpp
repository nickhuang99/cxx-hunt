#include <coroutine>
#include <cstdio>
int main(){
  auto h = std::coroutine_handle<>::from_address(nullptr);
  bool empty = !h;
  static_assert(std::is_same<std::coroutine_handle<>::promise_type, void>::value);
  std::printf("%d %d\n", empty ? 1 : 0, (int)h.done());
  return 0;
}
