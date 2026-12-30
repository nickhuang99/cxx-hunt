#include <random>
#include <cstdio>
#include <sstream>
#include <vector>
int main() {
    std::independent_bits_engine<std::mt19937, 32, unsigned int> a(7), b(7);
    std::independent_bits_engine<std::mt19937, 32, unsigned int> c(7 + 1);
    std::printf("eq=%d ne=%d self=%d\n", (int)(a == b), (int)(a != c), (int)(a == a));
    return 0;
}
