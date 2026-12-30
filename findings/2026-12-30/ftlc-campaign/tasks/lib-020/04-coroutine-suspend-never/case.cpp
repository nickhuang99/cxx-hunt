// coroutine/suspend_never — await_ready() == true, never suspends
#include <coroutine>
#include <type_traits>
#include <cstdio>
struct P {
  std::suspend_never initial_suspend() noexcept { return {}; }   // eager start
  std::suspend_always final_suspend() noexcept { return {}; }
  void return_void() {}
  void unhandled_exception() {}
};
struct Waiter {
  P get_return_object() { return P{}; }
  std::suspend_never initial_suspend() noexcept { return {}; }
  std::suspend_always final_suspend() noexcept { return {}; }
  void return_void() {}
  void unhandled_exception() {}
  std::suspend_never await_transform(std::suspend_never) noexcept { return {}; }
};
int main() {
  std::suspend_never s{};
  static_assert(std::is_default_constructible_v<std::suspend_never>);
  static_assert(std::is_empty_v<std::suspend_never>);
  static_assert(std::is_trivially_copyable_v<std::suspend_never>);
  bool ready = s.await_ready();
  s.await_suspend(std::coroutine_handle<>{});   // returns void; must not suspend
  s.await_resume();
  std::printf("ready=%d sizeof=%zu\n", (int)ready, sizeof(std::suspend_never));
  return ready ? 0 : 1;
}
