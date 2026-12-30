// min repro: std::exchange is not constexpr until C++20 (P0202R3) -> not a constant expression in C++14
#include <utility>
constexpr int g(int x) { int y = std::exchange(x, 2); return x + y; }
int main() { static_assert(g(1) == 3, "exchange in C++14 constant expression"); return 0; }
