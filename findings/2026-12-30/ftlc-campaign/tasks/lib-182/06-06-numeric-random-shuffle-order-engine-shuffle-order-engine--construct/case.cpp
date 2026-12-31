#include <random>
#include <cstdio>
#include <sstream>
#include <vector>
int main() {
    std::shuffle_order_engine<std::minstd_rand0, 8> a(5);
    std::shuffle_order_engine<std::minstd_rand0, 8> b(std::minstd_rand0(5));
    bool same = true;
    for (int i = 0; i < 100; ++i) if (a() != b()) same = false;
    std::printf("ctor_same=%d\n", (int)same);
    return 0;
}
