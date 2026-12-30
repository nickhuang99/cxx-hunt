// P0771R1 — std::function's move constructor should be noexcept (DR, applied retroactively)
#include <functional>
#include <type_traits>
#include <cstdio>
#include <utility>
#include <memory>

struct Payload {     // callable object with a large state, copyable (std::function requires copyable)
    int v;
    char pad[64] = {};
    Payload(int x) : v(x) {}
    int operator()(int a) const { return a + v; }
};
int free_fn(int a) { return a * 2; }

int main() {
    static_assert(std::is_nothrow_move_constructible_v<std::function<void()>>);
    static_assert(std::is_nothrow_move_constructible_v<std::function<int(int)>>);
    std::function<int(int)> f = Payload(10);
    int r1 = f(1);
    std::function<int(int)> g = std::move(f);   // P0771R1: noexcept move ctor
    int moved_from_empty = f ? 1 : 0;
    int r2 = g(2);
    std::function<int(int)> h = free_fn;        // function-pointer target: small-object path
    int r3 = h(4);
    std::function<int(int)> i = std::move(h);
    std::printf("r1=%d r2=%d moved_from_has=%d r3=%d i=%d\n", r1, r2, moved_from_empty, r3, i(5));
    return 0;
}
