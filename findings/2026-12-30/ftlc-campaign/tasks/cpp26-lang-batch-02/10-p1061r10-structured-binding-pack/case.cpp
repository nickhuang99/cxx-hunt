// P1061R10: structured bindings can introduce a pack (ISO C++26 [dcl.struct.bind])
#include <cstdio>
#include <tuple>
struct C { int x, y, z; };
template<class T> int f(T t) { auto [a, ...rest] = t; return (int)(a + sizeof...(rest)); }
template<class T> int h(T t) { auto [a, ...rest, z] = t; return (int)(a + z + sizeof...(rest)); }
template<class... Ts> int cnt(Ts&&... ts) { auto [...ps] = std::tuple{ts...}; return (int)sizeof...(ps); }
int main() {
    std::printf("%d %d %d %d\n", f(C{1,2,3}), h(C{1,2,3}), cnt(1,2,3,4), f(std::tuple{5,6}));
    return 0;
}
