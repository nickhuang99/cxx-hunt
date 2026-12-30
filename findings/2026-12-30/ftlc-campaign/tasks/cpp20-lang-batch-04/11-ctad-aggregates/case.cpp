// P1816R0 / P2082R1 CTAD for aggregates — aggregate template deduced from brace-init.
#include <cstdio>
#include <array>
template<class T, class U> struct Pair { T first; U second; };
template<class T> struct Wrap { T v; };
template<class T, int N> struct Arr { T data[N]; };
int main() {
    Pair p{1, 2.5};                 // deduce Pair<int, double>
    Wrap w{42};                     // deduce Wrap<int>
    Arr a{{1,2,3}};                 // deduce Arr<int, 3>
    static_assert(sizeof(p.first) == sizeof(int), "");
    static_assert(sizeof(w.v) == sizeof(int), "");
    printf("%d %.1f %d %d %zu\n", p.first, p.second, w.v, a.data[2], sizeof(a.data)/sizeof(int));
    std::array ar = {1,2,3,4};      // P1816: std::array aggregate CTAD (C++17)
    printf("%zu %d\n", ar.size(), ar[3]);
    return 0;
}
