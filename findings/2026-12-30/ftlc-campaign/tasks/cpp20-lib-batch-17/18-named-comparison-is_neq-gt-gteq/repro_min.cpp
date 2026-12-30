// repro_min: std::is_gt(1) must be rejected (int is not a comparison category)
#include <compare>
#include <cstdio>
int main() { std::printf("%d\n", (int)std::is_gt(1)); return 0; }
