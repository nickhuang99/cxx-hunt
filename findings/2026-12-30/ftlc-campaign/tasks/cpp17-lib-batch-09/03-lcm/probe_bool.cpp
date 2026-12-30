// minimal repro: std::lcm accepts bool arguments (ill-formed per [numeric.ops.lcm]/1)
#include <numeric>
#include <cstdio>
int main(){ std::printf("%d\n", (int)std::lcm(true, true)); return 0; }
