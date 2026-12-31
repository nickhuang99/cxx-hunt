#include <ios>
#include <cstdio>
int main() {
    std::ios_base::fmtflags f = std::ios_base::hex | std::ios_base::showbase;
    f &= ~std::ios_base::showbase;
    std::printf("is_hex=%d is_showbase=%d\n",
                (int)((f & std::ios_base::hex) != std::ios_base::fmtflags(0)),
                (int)((f & std::ios_base::showbase) != std::ios_base::fmtflags(0)));
    return 0;
}
