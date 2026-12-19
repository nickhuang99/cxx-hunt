// cppreference / w/cpp/coroutine/suspend_always — Example (draft)
// Requirement: C++20 <coroutine>
// Design purpose: an awaitable that ALWAYS suspends the coroutine; used to stop a coroutine at a point
// and resume it later from the caller (here: generator-like pair of values).
#include <coroutine>
#include <iostream>

struct generator {
    struct promise_type {
        int value = 0;
        generator get_return_object() { return generator{ std::coroutine_handle<promise_type>::from_promise(*this) }; }
        std::suspend_always initial_suspend() { return {}; }
        std::suspend_always final_suspend() noexcept { return {}; }
        std::suspend_always yield_value(int v) { value = v; return {}; }
        void return_void() {}
        void unhandled_exception() {}
    };
    std::coroutine_handle<promise_type> h;
    ~generator() { if (h) h.destroy(); }
    bool next() { h.resume(); return !h.done(); }
    int value() const { return h.promise().value; }
};

generator counter()
{
    co_yield 1;
    co_yield 2;
    co_yield 3;
}

int main()
{
    generator g = counter();
    while (g.next()) std::cout << g.value() << '\n';
}
