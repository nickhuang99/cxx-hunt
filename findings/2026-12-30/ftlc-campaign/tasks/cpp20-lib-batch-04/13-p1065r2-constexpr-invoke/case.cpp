// P1065R2 constexpr std::invoke() and related utilities (invoke, is_invocable, invoke_result)
// cppreference: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/functional/invoke.html
// Why: std::invoke and the invocability traits usable in constant evaluation & unevaluated contexts.
#include <functional>
#include <type_traits>
#include <cstdio>

struct S {
    int v = 5;
    constexpr int add(int x) const { return v + x; }
};
int freefn(int a) { return a * 2; }

constexpr int call_member() {
    S s;
    s.v = 3;
    return std::invoke(&S::add, s, 4);
}
static_assert(call_member() == 7);

constexpr int call_functor() {
    struct F { constexpr int operator()(int x) const { return x + 1; } };
    F f;
    return std::invoke(f, 9);
}
static_assert(call_functor() == 10);

constexpr int call_memobj() {
    S s; s.v = 12;
    int S::* pm = &S::v;
    return std::invoke(pm, s);
}
static_assert(call_memobj() == 12);

static_assert(std::is_invocable_v<decltype(&S::add), S, int>);
static_assert(!std::is_invocable_v<decltype(&S::add), S, const char*>);
static_assert(std::is_invocable_r_v<long, int(*)(int), int>);
static_assert(std::is_same_v<std::invoke_result_t<decltype(&S::add), S, int>, int>);

int main() {
    S s;
    printf("%d %d %d %d\n", call_member(), call_functor(), call_memobj(), std::invoke(&S::add, s, 1));
    printf("%d %d %d\n", freefn(4), (int)std::is_invocable_v<int(*)(int), int>,
           (int)std::is_nothrow_invocable_v<int(*)(int), int>);
    return 0;
}
