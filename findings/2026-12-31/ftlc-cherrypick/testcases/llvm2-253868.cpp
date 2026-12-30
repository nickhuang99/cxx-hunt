#include <coroutine>

struct T {
  T() = default;
  T(const T&) = delete;
  T(T&&) = default;
};

struct R {
  struct promise_type {
    R get_return_object() { return {}; }
    std::suspend_never initial_suspend() { return {}; }
    std::suspend_never final_suspend() noexcept { return {}; }
    void return_void() {}
    void unhandled_exception() {}
  };
};

R plain(T t) { co_return; }            // OK
R withConst(const T t) { co_return; }  // error

int main() {
  plain(T{});
  withConst(T{});
}
