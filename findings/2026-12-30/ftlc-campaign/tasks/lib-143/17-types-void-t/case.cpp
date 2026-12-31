#include <type_traits>
#include <cstdio>
template <class T, class = void> struct HasFoo : std::false_type {};
template <class T> struct HasFoo<T, std::void_t<decltype(std::declval<T>().foo())>> : std::true_type {};
struct A { int foo(); };
struct B {};
int main() {
    std::printf("a=%d b=%d\n", (int)HasFoo<A>::value, (int)HasFoo<B>::value);
    return 0;
}
