// P2564R3: consteval needs to propagate up (DR against C++20)
// An immediate-escalating expression inside an immediate-escalating function
// makes that function an immediate function.
#include <cstdio>

consteval int id(int i) { return i; }

template <class T>
constexpr int f(T t) { return t + id(t); }   // f<int> is promoted to consteval (id(t) is immediate-escalating)

template <class T>
constexpr int g(T t) { return t + id(42); }  // id(42) is already a constant: g is NOT promoted

constexpr int h(int t) { return t + id(42); } // non-template constexpr: id(42) constant, OK

static_assert(f(3) == 6);                     // f<int> callable in constant evaluation
static_assert(f(3.0) == 6.0);                 // f<double>, consteval too

auto p = &g<int>;                             // OK: g<int> is not an immediate function

int main() {
    constexpr int a = f(3);
    int r = p ? g(7) : 0;                     // runtime call to a non-immediate instantiation
    std::printf("f3=%d g=%d h=%d\n", a, r, h(7));
    return 0;
}
