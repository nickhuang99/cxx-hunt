// P0846R0 ADL and function templates that are not visible (ISO C++20 [basic.lookup.argdep])
#include <cstdio>
namespace N {
    struct S { int v; };
    template <int X> int f(S s) { return s.v + X; }     // function template in associated namespace
    template <class T> int g(T t) { return (int)sizeof(T) + 0; }
}
template <class T> int call_adl(T t) {
    return f<1>(t);            // C++20: template-id found by ADL even if `f` is not visible here
}
int main() {
    N::S s{10};
    std::printf("f=%d\n", call_adl(s));
    std::printf("g=%d\n", g(s));
    return 0;
}
