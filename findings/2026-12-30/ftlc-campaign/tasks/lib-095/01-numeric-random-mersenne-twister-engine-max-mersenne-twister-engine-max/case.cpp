#include <random>
#include <cstdio>
int main() {
    std::mt19937 e(5489u);
    unsigned long long mx = std::mt19937::max();
    unsigned long long lo = std::mt19937::min();
    std::printf("max_eq_mask=%d min=0=%d v_le_max=%d\n", (int)(mx == 0xFFFFFFFFull), (int)(lo == 0), (int)(e() <= mx));
    return 0;
}
