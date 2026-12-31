#include <functional>
#include <cstdio>
int main() {
    auto n = std::not_fn([](int x){ return x > 0; });
    std::printf("a=%d b=%d\n", (int)n(1), (int)n(-1));
    return 0;
}
