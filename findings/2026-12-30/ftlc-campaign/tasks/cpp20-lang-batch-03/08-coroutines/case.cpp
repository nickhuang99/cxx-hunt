#include <cstdio>
#include <coroutine>
#include <exception>
// P0912R5 coroutines
struct Generator {
    struct promise_type {
        int current = 0;
        Generator get_return_object() { return Generator{std::coroutine_handle<promise_type>::from_promise(*this)}; }
        std::suspend_always initial_suspend() { return {}; }
        std::suspend_always final_suspend() noexcept { return {}; }
        void return_void() {}
        std::suspend_always yield_value(int v) { current = v; return {}; }
        void unhandled_exception() { std::terminate(); }
    };
    std::coroutine_handle<promise_type> h;
    ~Generator() { if (h) h.destroy(); }
    int next() { h.resume(); return h.promise().current; }
    bool done() const { return h.done(); }
};
Generator range(int n) { for (int i = 0; i < n; ++i) co_yield i * i; }
struct Task {
    struct promise_type {
        Task get_return_object() { return {}; }
        std::suspend_never initial_suspend() { return {}; }
        std::suspend_never final_suspend() noexcept { return {}; }
        void return_void() {}
        void unhandled_exception() {}
    };
};
int counter = 0;
Task bump() { counter += 5; co_return; }
struct IntAwaitable {
    int v;
    bool await_ready() const noexcept { return true; }
    void await_suspend(std::coroutine_handle<>) const noexcept {}
    int await_resume() const noexcept { return v; }
};
struct CoVal {
    struct promise_type {
        int val = 0;
        CoVal get_return_object() { return {std::coroutine_handle<promise_type>::from_promise(*this)}; }
        std::suspend_always initial_suspend() { return {}; }
        std::suspend_always final_suspend() noexcept { return {}; }
        void return_value(int v) { val = v; }
        void unhandled_exception() {}
    };
    std::coroutine_handle<promise_type> h;
    int run() { h.resume(); return h.done() ? h.promise().val : -1; }
};
CoVal simple_co() { co_return 77; }
int main() {
    Generator g = range(4);
    int s = 0;
    while (true) { int v = g.next(); if (g.done()) break; s += v; std::printf("%d ", v); }
    bump();
    CoVal cv = simple_co();
    std::printf("| sum=%d counter=%d co=%d\n", s, counter, cv.run());
    cv.h.destroy();
    return 0;
}
