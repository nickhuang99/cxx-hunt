// P0595R2 std::is_constant_evaluated() (C++20)
// [why] Lets code detect whether it is being evaluated in a constant
// expression, so a constexpr function can use non-constexpr facilities at
// runtime (cppreference language/constant_expression.html#is_constant_evaluated,
// FTM __cpp_lib_is_constant_evaluated = 201811L).
#include <cstdio>
#include <type_traits>

constexpr int f(int i) {
    if (std::is_constant_evaluated())
        return i * 2;
    else
        return i + 100;
}

constexpr int g() {
    if consteval { return 1; } else { return 2; }
}

int main() {
    constexpr int a = f(5);          // 10 at compile time
    int rt = f(5);                   // 105 at run time
    constexpr int b = g();           // 1
    int x = 0;
    bool in_runtime = std::is_constant_evaluated();
    std::printf("%d %d %d %d %d\n", a, rt, b, (int)in_runtime, (int)std::is_same_v<decltype(std::is_constant_evaluated()), bool>);
    std::printf("%d\n", (int)std::is_constant_evaluated() == 0);
    (void)x;
#ifdef __cpp_lib_is_constant_evaluated
    std::printf("%ld\n", (long)__cpp_lib_is_constant_evaluated);
#else
    std::printf("noFTM\n");
#endif
    return 0;
}
