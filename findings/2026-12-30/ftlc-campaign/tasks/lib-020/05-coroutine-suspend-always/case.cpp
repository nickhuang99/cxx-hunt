// coroutine/suspend_always — await_ready() == false, always suspends; used to manually drive a coroutine
#include <coroutine>
#include <type_traits>
#include <cstdio>
struct Task {
  struct promise_type {
    int value = 0;
    Task get_return_object() { return Task{std::coroutine_handle<promise_type>::from_promise(*this)}; }
    std::suspend_always initial_suspend() noexcept { return {}; }   // lazy start
    std::suspend_always final_suspend() noexcept { return {}; }
    void return_value(int v) { value = v; }
    void unhandled_exception() {}
  };
  std::coroutine_handle<promise_type> h;
  ~Task() { if (h) h.destroy(); }
};
Task run() { co_return 42; }
int main() {
  std::suspend_always s{};
  static_assert(!std::is_default_constructible_v<std::suspend_always> == false);
  static_assert(std::is_empty_v<std::suspend_always>);
  bool ready = s.await_ready();
  s.await_suspend(std::coroutine_handle<>{});
  s.await_resume();
  Task t = run();
  bool lazy = !t.h.done();
  t.h.resume();
  int v = t.h.promise().value;
  std::printf("ready=%d lazy=%d value=%d done=%d\n", (int)ready, (int)lazy, v, (int)t.h.done());
  return (!ready && lazy && v == 42) ? 0 : 1;
}
