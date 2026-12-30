#include <functional>
#include <cstdio>
#include <tuple>
int add3(int a, int b, int c){ return a*100 + b*10 + c; }
struct S { int m(int x){ return x*2; } };
int main(){
    auto f = std::bind_front(add3, 1, 2);
    static_assert(std::is_same_v<decltype(f(3)), int>);
    auto g = std::bind_back(add3, 5, 6);
    int r = 0;
    auto s = std::bind_front(&S::m, S{});
    std::printf("%d %d %d\n", f(3), g(1), s(21));
}
