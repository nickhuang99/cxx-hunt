#include <coroutine>
#include <type_traits>
#include <cstdio>
int main(){
  std::noop_coroutine_promise p;
  std::coroutine_handle<std::noop_coroutine_promise> h = std::coroutine_handle<std::noop_coroutine_promise>::from_promise(p);
  std::noop_coroutine_promise& q = h.promise();
  std::printf("%d\n", &q == &p ? 1 : 0);
  return 0;
}
