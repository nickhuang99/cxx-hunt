#include <concepts>
#include <cstdio>
struct P { int a; bool operator==(const P&) const = default; bool operator<(const P& o) const { return a < o.a; } };
int main(){ std::printf("eq=%d ord=%d\n", (int)std::equality_comparable<P>, (int)std::totally_ordered<P>); }
