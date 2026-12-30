// P0734R0 Concepts (ISO C++20 [temp.pre], [temp.constr], [expr.prim.id.ua])
#include <cstdio>
#include <type_traits>
template <class T> concept Integral = std::is_integral_v<T>;
template <class T> concept Signed = Integral<T> && std::is_signed_v<T>;
template <class T> concept Small = requires(T t) { sizeof(t) <= 4; };
template <Signed T> T half(T v) { return v / 2; }
template <class T> requires Integral<T> && Signed<T> T quarter(T v) { return v / 4; }
template <Integral T> T pick(T v) { return v; }
template <Signed T> T pick(T v) { return v + 1; }   // more constrained -> chosen for signed integrals
int main() {
    std::printf("half=%d quarter=%d pick=%d picku=%d\n", half(-10), quarter(-10), pick(-1), pick(3u));
    static_assert(Integral<int> && !Integral<double> && Signed<int>);
    static_assert(requires { half(1); });
    std::printf("ok\n");
    return 0;
}
