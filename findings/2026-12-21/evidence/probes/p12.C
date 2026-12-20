// coroutine simple generator via C++20 (guard with #if for missing coroutine header)
#if __has_include(<coroutine>)
#include <coroutine>
struct t { struct promise_type { t get_return_object(){return{};} std::suspend_never initial_suspend(){return{};} std::suspend_never final_suspend() noexcept {return{};} void return_void(){} void unhandled_exception(){} }; };
t f(){ co_return; }
#else
#error no coroutine
#endif
int main(){}
