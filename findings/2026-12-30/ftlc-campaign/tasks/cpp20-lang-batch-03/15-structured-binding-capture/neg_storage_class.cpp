#include <utility>
// P1091R3/P1381R1: storage-class specifier on structured binding (thread_local/static) at block scope
struct P { int x; int y; };
int main() {
    static auto [s1, s2] = P{1, 2};
    return s1 + s2;
}
