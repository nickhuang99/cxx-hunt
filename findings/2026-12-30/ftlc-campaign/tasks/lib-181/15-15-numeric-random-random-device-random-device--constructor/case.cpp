#include <random>
#include <cstdio>
int main() {
    std::random_device rd;
    auto a = rd(), b = rd();
    std::printf("range_ok=%d\n", (int)(a <= rd.max() && b <= rd.max()));
    return 0;
}
