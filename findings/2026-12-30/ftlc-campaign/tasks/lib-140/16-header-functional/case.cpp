#include <functional>
#include <cstdio>
int main() {
    std::function<int(int)> f = [](int x){ return x + 1; };
    std::printf("f=%d less=%d\n", f(1), (int)std::less<int>()(1, 2));
    return 0;
}
