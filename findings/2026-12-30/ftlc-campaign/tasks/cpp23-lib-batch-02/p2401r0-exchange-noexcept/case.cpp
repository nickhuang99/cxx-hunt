// P2401R0: conditional noexcept on std::exchange
#include <utility>
#include <cstdio>
#include <type_traits>

struct A {
    A() = default;
    A(A&&) noexcept {}
    A& operator=(A&&) noexcept { return *this; }
};
struct NotNothrow {
    NotNothrow() = default;
    NotNothrow(NotNothrow&&) {}
    NotNothrow& operator=(NotNothrow&&) { return *this; }
};

int main() {
    static_assert(noexcept(std::exchange(std::declval<A&>(), std::declval<A>())));
    static_assert(!noexcept(std::exchange(std::declval<NotNothrow&>(), std::declval<NotNothrow>())));
    static_assert(noexcept(std::exchange(std::declval<int&>(), 1)));
    A a;
    A b = std::exchange(a, A{});
    NotNothrow n1;
    NotNothrow n2 = std::exchange(n1, NotNothrow{});
    (void)b; (void)n2;
    int x = 1;
    int y = std::exchange(x, 9);
    std::printf("xchg=%d,%d noexcept_A=%d noexcept_NN=%d\n", y, x,
                (int)noexcept(std::exchange(a, A{})),
                (int)noexcept(std::exchange(n1, NotNothrow{})));
    return 0;
}
