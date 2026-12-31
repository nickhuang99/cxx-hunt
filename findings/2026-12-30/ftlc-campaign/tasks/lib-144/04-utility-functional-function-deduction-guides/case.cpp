#include <functional>
#include <cstdio>
#include <type_traits>
int g(int x) { return x * 2; }
int main() {
    std::function f(g);            // deduces function<int(int)>
    std::function h = [](double d){ return (int)d; };
    std::printf("f=%d h=%d is_fn=%d\n", f(3), h(2.5),
        (int)std::is_same<decltype(f), std::function<int(int)>>::value);
    return 0;
}
