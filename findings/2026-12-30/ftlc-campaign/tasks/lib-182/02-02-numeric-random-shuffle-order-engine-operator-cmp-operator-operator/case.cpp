#include <random>
#include <cstdio>
#include <sstream>
#include <vector>
int main() {
    std::shuffle_order_engine<std::minstd_rand0, 8> a(5), b(5);
    std::shuffle_order_engine<std::minstd_rand0, 8> c(5 + 1);
    std::printf("eq=%d ne=%d self=%d\n", (int)(a == b), (int)(a != c), (int)(a == a));
    return 0;
}
