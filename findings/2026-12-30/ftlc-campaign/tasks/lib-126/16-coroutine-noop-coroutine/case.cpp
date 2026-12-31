#include <coroutine>
#include <cstdio>
int main(){
  std::coroutine_handle<> h = std::noop_coroutine();
  std::printf("%d %d\n", h ? 1 : 0, h.done() ? 1 : 0);
  return 0;
}
