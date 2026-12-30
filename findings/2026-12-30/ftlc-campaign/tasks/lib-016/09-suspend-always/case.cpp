#include <coroutine>
#include <cstdio>
struct Runner {
  struct promise_type {
    Runner get_return_object(){ return Runner{std::coroutine_handle<promise_type>::from_promise(*this)}; }
    std::suspend_always initial_suspend() noexcept { return {}; }
    std::suspend_always final_suspend() noexcept { return {}; }
    void return_void() {}
    void unhandled_exception() {}
  };
  std::coroutine_handle<promise_type> h;
  explicit Runner(std::coroutine_handle<promise_type> x) : h(x) {}
  Runner(Runner&& o) noexcept : h(o.h) { o.h = {}; }
  ~Runner() { if (h) h.destroy(); }
};
static Runner f(int& hit){ co_await std::suspend_always{}; hit++; }
int main(){
  constexpr std::suspend_always s{};
  static_assert(!s.await_ready());
  static_assert(noexcept(s.await_suspend(std::coroutine_handle<>{})));
  static_assert(noexcept(s.await_resume()));
  int hit = 0;
  { Runner r = f(hit); printf("%d\n", hit); r.h.resume(); printf("%d %d\n", hit, (int)r.h.done()); }
}
