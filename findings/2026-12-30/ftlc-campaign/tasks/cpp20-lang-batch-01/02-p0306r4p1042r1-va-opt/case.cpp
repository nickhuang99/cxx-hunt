// P0306R4 __VA_OPT__ + P1042R1 (ISO C++20 [cpp.replace])
#include <cstdio>
#define F(a, ...) f(a __VA_OPT__(,) __VA_ARGS__)
#define G(...) g(0 __VA_OPT__(+ 10))        // no args -> g(0); args -> g(0 + 10)
#define STR(...) #__VA_OPT__(x)
#define NUM(...) 0 __VA_OPT__(+ 1)
static int f(int a, int b = 0, int c = 0) { return a * 100 + b * 10 + c; }
static int g(int v) { return v; }
int main() {
    std::printf("r1=%d %d\n", F(1, 2, 3), F(4));
    std::printf("r2=%d %d\n", G(), G(a));
    std::printf("str=[%s][%s]\n", STR(), STR(z));
    std::printf("num=%d %d\n", NUM(), NUM(x));
    return 0;
}
