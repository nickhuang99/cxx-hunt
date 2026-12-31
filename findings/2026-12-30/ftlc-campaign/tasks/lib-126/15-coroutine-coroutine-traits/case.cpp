#include <coroutine>
#include <type_traits>
struct Awaitable { bool await_ready(){return true;} void await_suspend(std::coroutine_handle<>){ } void await_resume(){} };
struct Promise { Awaitable get_return_object(){return {};} };
template<> struct std::coroutine_traits<Awaitable, int> { using promise_type = Promise; };
static_assert(std::is_same<std::coroutine_traits<Awaitable, int>::promise_type, Promise>::value);
int main(){ return 0; }
