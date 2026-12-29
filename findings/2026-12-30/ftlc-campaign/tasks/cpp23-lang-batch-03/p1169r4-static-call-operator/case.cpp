// P1169R4 static operator()
#include <cstdio>
struct F { static int operator()(int x) { return x * 2; } };
int main() { F f; std::printf("%d %d\n", F{}(21), f(21)); }
