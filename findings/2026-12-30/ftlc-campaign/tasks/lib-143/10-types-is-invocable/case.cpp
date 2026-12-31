#include <type_traits>
#include <cstdio>
int f(int);
struct F { int operator()(double) const; };
int main() {
    std::printf("f=%d F=%d bad=%d ret=%d\n",
        (int)std::is_invocable<decltype(f), int>::value,
        (int)std::is_invocable<F, int>::value,
        (int)std::is_invocable<decltype(f), const char*>::value,
        (int)std::is_invocable_r<int, decltype(f), int>::value);
    return 0;
}
