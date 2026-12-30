    ReturnObject get_return_object() {
        return ReturnObject {
            .h_ = std::coroutine_handle<promise_type>::from_promise(*this)
        };
    }
    std::suspend_never initial_suspend() { return {}; }
    std::suspend_never final_suspend() noexcept { return {}; }
    void unhandled_exception() {}
    void return_value(int a){}
};