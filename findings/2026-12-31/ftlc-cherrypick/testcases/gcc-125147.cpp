#include <coroutine>

struct Task {
    struct promise_type {
        Task get_return_object() { return {}; }
        std::suspend_never initial_suspend() { return {}; }
        std::suspend_never final_suspend() noexcept { return {}; }
        void return_void() {}
        void unhandled_exception() {}
    };
};

struct Stream {
    struct Awaitable {
        bool await_ready() { return true; }
        void await_suspend(std::coroutine_handle<>) {}
        int *await_resume() { return nullptr; }
    };
    Awaitable next() { return {}; }
};

Task example() {
    for (Stream s; auto val = co_await s.next();) {
        (void)val;
    }
}
