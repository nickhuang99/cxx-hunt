#include <cstdlib>
#include <cstdio>
int main() {
    std::div_t d = std::div(17, 5);
    std::ldiv_t l = std::ldiv(17L, 5L);
    std::lldiv_t ll = std::lldiv(17LL, 5LL);
    std::printf("d=%d/%d l=%ld/%ld ll=%lld/%lld\n", d.quot, d.rem, l.quot, l.rem,
                (long long)ll.quot, (long long)ll.rem);
    return 0;
}
