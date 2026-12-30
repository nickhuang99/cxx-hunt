#include <ios>
#include <cstdio>
int main() {
    std::streampos p(10);
    std::streamoff o = p;
    std::streampos q = p + std::streamoff(5);
    std::printf("o=%ld q=%ld eq=%d\n", (long)o, (long)q, (int)(q == std::streampos(15)));
    return 0;
}
