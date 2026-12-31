#include <algorithm>
#include <cstdio>
int main() {
    std::printf("min=%d max=%d\n", std::min(3, 5), std::max(3, 5));
    std::printf("init=%d\n", std::min({4, 2, 8}));
    return 0;
}
