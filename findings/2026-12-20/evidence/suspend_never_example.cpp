// cppreference / w/cpp/coroutine/suspend_never — Example (draft)
// Requirement: C++20 <coroutine>
// Design purpose: an awaitable that NEVER suspends: execution continues immediately
// (the counterpart of suspend_always). Here it is used as initial_suspend so the
// coroutine starts eagerly.
#include <coroutine>
#include <iostream>

struct task {
    struct promise_type {
        task get_return_object() { return {}; }
        std::suspend_never initial_suspend() { return {}; }
        std::suspend_never final_suspend() noexcept { return {}; }
        void return_void() {}
        void unhandled_exception() {}
    };
};

task eager()
{
    std::cout << "coroutine body ran eagerly\n";
    co_return;
}

int main()
{
    std::cout << "before\n";
    eager();
    std::cout << "after\n";
}
