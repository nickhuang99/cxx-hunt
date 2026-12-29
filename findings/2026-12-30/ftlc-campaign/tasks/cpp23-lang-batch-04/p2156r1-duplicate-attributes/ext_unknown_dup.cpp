// Edge probe: an unknown attribute repeated in the same list is ignored (CWG 2538 / P2156R1)
#include <cstdio>
[[foo]] [[foo]] int f() { return 1; }
[[foo, foo]] int g() { return 2; }
int main() { std::printf("%d %d\n", f(), g()); return 0; }
