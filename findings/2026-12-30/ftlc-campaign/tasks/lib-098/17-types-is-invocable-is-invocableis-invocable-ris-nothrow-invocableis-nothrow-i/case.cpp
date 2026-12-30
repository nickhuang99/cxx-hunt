#include <type_traits>
#include <cstdio>
int f(int); void g();
int main() {
    std::printf("inv=%d not=%d r=%d\n", (int)std::is_invocable<decltype(f), int>::value, (int)std::is_invocable<decltype(g)>::value, (int)std::is_invocable_r<int, decltype(f), int>::value);
    return 0;
}
