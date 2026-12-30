// P0627R6: std::unreachable
#include <utility>
#include <cstdio>

int f(int x) {
    if (x > 0) return 1;
    if (x == 0) return 0;
    std::unreachable();
}

int g(int k) {
    switch (k) {
        case 1: return 10;
        case 2: return 20;
        default: std::unreachable();
    }
}

int main() {
    std::printf("f=%d,%d g=%d,%d\n", f(5), f(0), g(1), g(2));
    return 0;
}
