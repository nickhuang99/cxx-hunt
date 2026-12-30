#include <coroutine>
#include <cstdio>
#include <type_traits>
struct Gen {
  struct promise_type {
    int value = 0;
    Gen get_return_object(){ return Gen{std::coroutine_handle<promise_type>::from_promise(*this)}; }
    std::suspend_always initial_suspend() noexcept { return {}; }
    std::suspend_always final_suspend() noexcept { return {}; }
    std::suspend_always yield_value(int v){ value = v; return {}; }
    void return_void(){}
    void unhandled_exception(){}
  };
  std::coroutine_handle<promise_type> h;
  ~Gen(){ if (h) h.destroy(); }
};
Gen g(){ co_yield 1; co_yield 2; }
int main(){
  auto gen = g();
  int s = 0;
  while (!gen.h.done()) {
    gen.h.resume();
    if (gen.h.done()) break;
    s += gen.h.promise().value;
  }
  static_assert(std::is_same_v<std::coroutine_traits<Gen, int>::promise_type, Gen::promise_type>);
  std::suspend_always sa; std::suspend_never sn;
  std::coroutine_handle<> nh = std::noop_coroutine();
  nh.resume();
  std::printf("%d %d %d %d\n", s, (int)sa.await_ready(), (int)sn.await_ready(), (int)(gen.h && gen.h.done()));
}
