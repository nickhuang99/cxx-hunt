// C++ named requirement: LiteralType (C++11) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/named_req/LiteralType.html
#include <cstdio>
struct L { int x; constexpr L(int v): x(v) {} };
constexpr L g{3};
int main(){ constexpr L l{4}; printf("%d %d\n", g.x, l.x); return 0; }
