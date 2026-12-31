#include <concepts>
#include <cstdio>
struct P { bool operator()(int x) const { return x > 0; } };
int main(){ std::printf("%d\n", (int)std::predicate<P, int>); }
