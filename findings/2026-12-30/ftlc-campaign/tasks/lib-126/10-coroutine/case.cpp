#include <coroutine>
#include <cstdio>
struct Task {
  struct promise_type {
    Task get_return_object() { return Task{std::coroutine_handle<promise_type>::from_promise(*this)}; }
    std::suspend_never initial_suspend() noexcept { return {}; }
    std::suspend_never final_suspend() noexcept { return {}; }
    void return_void() {}
    void unhandled_exception() {}
  };
  std::coroutine_handle<promise_type> h;
  ~Task() { if (h) h.destroy(); }
};
static int hits = 0;
Task f() { ++hits; co_return; }
int main(){ { Task t = f(); (void)t; } std::printf("hits=%d\n", hits); return 0; }
