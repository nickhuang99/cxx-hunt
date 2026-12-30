#include <cstdio>

int main() {
    volatile int source = 4;
    const int step = source;
    auto sum = [step](this auto self, int n) -> int {
        return n ? self(n - 1) + step : 0;
    };
    std::printf("%d\n", sum(3));
}
