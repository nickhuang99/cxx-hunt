#include <random>
#include <cstdio>
#include <sstream>
#include <vector>
int main() {
    std::mt19937 a(7), b(7);
    std::mt19937 c(7 + 1);
    std::printf("eq=%d ne=%d self=%d\n", (int)(a == b), (int)(a != c), (int)(a == a));
    return 0;
}
