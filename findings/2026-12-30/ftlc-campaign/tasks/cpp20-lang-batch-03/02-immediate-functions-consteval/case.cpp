#include <cstdio>
#include <cstddef>
#include <new>
// P1073R3 immediate (consteval) functions
consteval int sq(int x) { return x * x; }
consteval int defarg(int x = 4) { return x + 1; }
struct S {
    int v;
    consteval S(int x) : v(x * 3) {}
    consteval int get() const { return v; }
};
consteval std::size_t arr_len(int) { return 7; }
int main() {
    constexpr int a = sq(5);
    static_assert(a == 25);
    static_assert(defarg() == 5);
    constexpr S s(7);
    static_assert(s.get() == 21);
    auto lam = []() consteval { return 11; };
    static_assert(lam() == 11);
    static_assert(arr_len(0) == 7);
    int arr[arr_len(1)] = {};
    std::printf("%d %d %d %d %d %d\n", a, sq(3), s.get(), defarg(1), lam(), (int)(sizeof arr / sizeof arr[0]));
    std::printf("__cpp_consteval=%ld\n", (long)__cpp_consteval);
    return 0;
}
