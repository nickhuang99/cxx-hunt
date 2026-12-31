#include <cstdio>

struct F {
    static consteval int f(int v) {
        if consteval {
            return v * 10;
        } else {
            return -1;
        }
    }
};

int main() {
    auto g = []() consteval {
        return [](int x) {
            return F::f(x);
        };
    }();

    int x = 42;
    int r = g(sizeof(x));
    std::printf("%d\n", r);
    return 0;
}
