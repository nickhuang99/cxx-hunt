#include <coroutine>
#include <type_traits>
#include <cstdio>
#include <cstdlib>
struct Tag {};
static std::coroutine_handle<> g_handle;
struct MyPromise {
  int value = 0;
  MyPromise() { g_handle = std::coroutine_handle<MyPromise>::from_promise(*this); }
  Tag get_return_object() { return Tag{}; }
  std::suspend_never initial_suspend() noexcept { return {}; }
  std::suspend_always final_suspend() noexcept { return {}; }
  void return_value(int v) { value = v; }
  void unhandled_exception() { std::abort(); }
};
namespace std {
template<class... Args>
struct coroutine_traits<Tag, Args...> { using promise_type = MyPromise; };
}
Tag compute(int x) { co_return x * 2; }
static_assert(std::is_same_v<std::coroutine_traits<Tag, int>::promise_type, MyPromise>);
int main() {
  Tag t = compute(21); (void)t;
  std::coroutine_handle<MyPromise> h = std::coroutine_handle<MyPromise>::from_address(g_handle.address());
  printf("%d %d\n", (int)h.done(), h.promise().value);
  h.destroy();
}
