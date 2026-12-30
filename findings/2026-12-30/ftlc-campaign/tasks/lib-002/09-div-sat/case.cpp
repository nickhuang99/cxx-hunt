#include <numeric>
#include <cstdio>
int main(){ printf("%d %d\n", (int)std::div_sat(-32768, -1), (int)std::div_sat(100, -3)); }
