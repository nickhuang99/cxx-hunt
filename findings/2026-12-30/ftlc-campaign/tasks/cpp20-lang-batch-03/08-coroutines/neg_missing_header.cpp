// std::terminate used without including <exception> (only <coroutine>): should be ill-formed
#include <coroutine>
struct T { struct promise_type { T get_return_object(){return{};} std::suspend_never initial_suspend(){return{};} std::suspend_never final_suspend() noexcept{return{};} void return_void(){} void unhandled_exception(){ std::terminate(); } }; };
T f(){ co_return; }
int main(){ f(); return 0; }
