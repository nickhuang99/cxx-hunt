#include <numeric>
#include <vector>
#include <cstdio>
int main() {
    std::vector<int> v(4);
    std::iota(v.begin(), v.end(), 1);
    std::printf("%d%d%d%d gcd=%d lcm=%d\n", v[0], v[1], v[2], v[3], std::gcd(12, 18), std::lcm(4, 6));
    return 0;
}
