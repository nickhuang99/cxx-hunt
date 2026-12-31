#include <random>
#include <cstdio>
int main() {
    std::random_device rd;
    auto r = rd();
    std::printf("rd_has_range=%d\n", (int)(r == r));
    return 0;
}
