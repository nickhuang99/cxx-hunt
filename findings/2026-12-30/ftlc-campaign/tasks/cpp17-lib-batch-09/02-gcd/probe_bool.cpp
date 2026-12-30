// minimal repro: std::gcd accepts bool arguments (ill-formed per [numeric.ops.gcd]/1)
#include <numeric>
#include <cstdio>
int main(){ std::printf("%d\n", (int)std::gcd(true, false)); return 0; }
