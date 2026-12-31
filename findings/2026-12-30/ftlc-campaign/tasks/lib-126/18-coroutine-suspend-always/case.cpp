#include <coroutine>
#include <cstdio>
int main(){
  std::suspend_always s;
  std::printf("%d\n", s.await_ready() ? 1 : 0);
  s.await_suspend(nullptr);
  s.await_resume();
  return 0;
}
