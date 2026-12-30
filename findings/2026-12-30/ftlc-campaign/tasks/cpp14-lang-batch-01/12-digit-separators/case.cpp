// N3781 — Single quote as digit separator (C++14): between digits in integer,
// floating, hexadecimal/binary/octal literals and exponents.
#include <cstdio>

int main() {
    int a = 1'000'000;
    int d = 1'2'3;
    unsigned long long b = 0xDEAD'BEEF'CAFEULL;
    unsigned c = 0b1010'1010u;
    int oct = 07'7'7;
    double e = 1'234.5'6;
    double f = 1'2e1'0;
    double g = 0x1'2p1'0;
    const char* s = "1'000 not a separator";
    char ch = '\'';
    const char q = 'a';
    long long big = 9'223'372'036'854'775'807LL;
    std::printf("a=%d d=%d b=%llu c=%u oct=%d e=%.2f f=%.0f g=%.0f s=%s ch=%d q=%c big=%lld\n",
                a, d, b, c, oct, e, f, g, s, (int)ch, q, big);
    return 0;
}
