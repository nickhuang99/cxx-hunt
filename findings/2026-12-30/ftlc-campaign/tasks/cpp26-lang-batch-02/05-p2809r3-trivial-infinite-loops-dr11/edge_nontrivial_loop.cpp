#include <cstdio>
int f(int x) { while (x) { if (x == 5) return x; --x; } return 0; }
int main() { std::printf("%d\n", f(10)); return 0; }
