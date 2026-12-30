#include <numeric>
#include <cstdio>
int main(){ printf("%d %d %d\n", (int)std::mul_sat(1000, 1000), (int)std::mul_sat(-1000, 1000), (int)std::mul_sat<signed char>(20, 20)); }
