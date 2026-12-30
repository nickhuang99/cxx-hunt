#include <functional>
#include <type_traits>
#include <cstdio>
int plain(int x){ return x + 1; }
struct S { int m(int x) const noexcept { return x * 2; } };
int main(){
    S s;
    int r = std::invoke_r<int>(plain, 1);
    static_assert(std::is_same_v<decltype(std::invoke_r<long>(plain, 1)), long>);
    static_assert(noexcept(std::invoke_r<int>(&S::m, s, 1)));
    int r2 = std::invoke_r<int>(&S::m, s, 21);
    int r3 = std::invoke_r<int>(&S::m, &s, 4);
    double r4 = std::invoke_r<double>(plain, 2);
    int r5 = std::invoke_r<int>([](){ return 7; });
    std::printf("%d %d %d %.1f %d\n", r, r2, r3, r4, r5);
}
