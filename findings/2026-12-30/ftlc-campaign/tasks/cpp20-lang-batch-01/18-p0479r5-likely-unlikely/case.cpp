// P0479R5 Attributes [[likely]] and [[unlikely]] (ISO C++20 [dcl.attr.likelihood])
#include <cstdio>
int branch(int i) {
    if (i > 0) [[likely]] { return 1; }
    else [[unlikely]] { return 0; }
}
int sw(int i) {
    switch (i) {
        case 1: [[likely]] return 10;
        case 2: [[unlikely]] return 20;
        default: return 30;
    }
}
int main() {
    int s = 0;
    for (int i = -1; i < 3; ++i) s += branch(i) + sw(i);
    std::printf("s=%d\n", s);
    return 0;
}
