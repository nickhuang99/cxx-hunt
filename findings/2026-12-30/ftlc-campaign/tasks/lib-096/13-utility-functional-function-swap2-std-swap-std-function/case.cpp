#include <functional>
#include <cstdio>
int main() {
    std::function<int(int)> f = [](int x){ return x + 1; };
    std::function<int(int)> g = [](int x){ return x * 2; };
    std::swap(f, g);
    std::printf("f=%d g=%d\n", f(5), g(5));
    return 0;
}
