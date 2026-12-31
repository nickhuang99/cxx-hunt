#include <random>
#include <cstdio>
#include <sstream>
#include <vector>
int main() {
    std::discard_block_engine<std::ranlux24_base, 5, 2> a(11), b(11);
    std::discard_block_engine<std::ranlux24_base, 5, 2> c(11 + 1);
    std::printf("eq=%d ne=%d self=%d\n", (int)(a == b), (int)(a != c), (int)(a == a));
    return 0;
}
