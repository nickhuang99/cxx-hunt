#include <cstdio>
// P1002R1: try-catch blocks allowed in constexpr functions (throwing path evaluated at runtime)
constexpr int safe_div(int a, int b) {
    try {
        if (b == 0) throw 42;
        return a / b;
    } catch (int e) {
        return -e;
    } catch (...) {
        return -1;
    }
}
constexpr int nonzero_path() {
    int t = 0;
    try { t = safe_div(10, 2); } catch (...) { t = 99; }
    return t;
}
static_assert(nonzero_path() == 5, "constexpr try/catch non-throwing path");
int main() {
    std::printf("%d %d %d %d\n", nonzero_path(), safe_div(9, 3), safe_div(1, 0), safe_div(1, 1));
    return 0;
}
