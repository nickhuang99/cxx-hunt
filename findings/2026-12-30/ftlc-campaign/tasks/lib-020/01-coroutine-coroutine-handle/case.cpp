// coroutine/coroutine_handle — Promise specialization: from_promise / promise / done / address / from_address
#include <coroutine>
#include <cstdio>
struct Task {
  struct promise_type {
    int value = 0;
    Task get_return_object() { return Task{std::coroutine_handle<promise_type>::from_promise(*this)}; }
    std::suspend_never initial_suspend() noexcept { return {}; }
    std::suspend_always final_suspend() noexcept { return {}; }
    void return_value(int v) { value = v; }
    void unhandled_exception() {}
  };
  std::coroutine_handle<promise_type> h;
  ~Task() { if (h) h.destroy(); }
};
Task make(int v) { co_return v; }
int main() {
  Task t = make(7);
  auto h = t.h;
  std::printf("bool=%d done=%d value=%d nonnull=%d roundtrip=%d selfcmp=%d\n",
              (int)bool(h), (int)h.done(), h.promise().value,
              (int)(h.address() != nullptr),
              (int)(h == std::coroutine_handle<Task::promise_type>::from_address(h.address())),
              (int)(h == t.h));
  return (bool(h) && h.done() && h.promise().value == 7) ? 0 : 1;
}
