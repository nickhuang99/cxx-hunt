// P2893R3: variadic friends (ISO C++26 [dcl.friend])
#include <cstdio>
template<class... Ts> struct H { friend Ts...; private: int h = 42; };
struct F1 { int get(H<F1>& o) const { return o.h; } };
template<class... Ts> struct H2 { friend Ts...; private: int h = 9; };
struct G1 { int peek(H2<G1, G1>& o) const { return o.h; } };
int main() {
    H<F1> h; F1 f1;
    H2<G1, G1> h2; G1 g1;
    std::printf("%d %d\n", f1.get(h), g1.peek(h2));
    return 0;
}
