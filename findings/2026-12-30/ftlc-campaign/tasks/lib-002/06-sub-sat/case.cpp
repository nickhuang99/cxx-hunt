#include <numeric>
#include <cstdio>
int main(){ printf("%d %d %d\n", (int)std::sub_sat(-120, 100), (int)std::sub_sat(100, 200), (int)std::sub_sat<signed char>(-100, 100)); }
