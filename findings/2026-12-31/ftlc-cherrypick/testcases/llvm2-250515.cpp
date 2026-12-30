#include <type_traits>
template <
    typename T,
    typename = typename std::enable_if<std::is_trivially_copyable<T>::value>::type
>
constexpr void f(T) {
    struct S { } s;
    return f(s);
}
void g(int a) {
    return f(a);
}
