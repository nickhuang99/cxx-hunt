// repro_min: std::is_eq requires a comparison category argument; int must be rejected
#include <compare>
#include <cstdio>
int main() { std::printf("%d\n", (int)std::is_eq(1)); return 0; }
