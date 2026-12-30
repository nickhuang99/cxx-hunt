#include <coroutine>
#include <cstdio>
#include <exception>
#include <pthread.h>

struct Task {
  struct promise_type {
    Task get_return_object() { return {std::coroutine_handle<promise_type>::from_promise(*this)}; }
    std::suspend_never initial_suspend() noexcept { return {}; }
    std::suspend_always final_suspend() noexcept { return {}; }
    void return_void() {}
    void unhandled_exception() { std::terminate(); }
  };
  std::coroutine_handle<promise_type> h;
};

bool same_thread;

Task f() {
  pthread_t before = pthread_self();
  co_await std::suspend_always{};
  same_thread = before == pthread_self();
}

int main() {
  Task t = f();
  pthread_t other;
  pthread_create(&other, nullptr, [](void *p) -> void * {
    std::coroutine_handle<>::from_address(p).resume();
    return nullptr;
  }, t.h.address());
  pthread_join(other, nullptr);
  std::puts(same_thread ? "WRONG: same thread" : "ok: different threads");
  t.h.destroy();
  return same_thread;
}
