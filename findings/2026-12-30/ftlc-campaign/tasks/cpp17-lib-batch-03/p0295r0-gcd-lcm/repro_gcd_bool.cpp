// minimal repro: std::gcd with bool arguments is ill-formed by [numeric.ops.gcd]/1
// (C11/ISO: "If either M or N is not an integer type, or if either is (possibly
// cv-qualified) bool, the program is ill-formed.")
#include <numeric>
#include <cstdio>
int main() {
    std::printf("%d\n", (int)std::gcd(true, false));
    std::printf("%d\n", (int)std::lcm(true, true));
    return 0;
}
