// std::from_chars (C++17): integers with base, error codes, ptr on partial parse, floating point
#include <charconv>
#include <cstdio>
#include <cstring>
#include <system_error>
int main() {
    const char* s = "x123";
    int v = 0;
    auto r = std::from_chars(s + 1, s + 4, v);
    printf("int=%d consumed=%ld ec=%d\n", v, (long)(r.ptr - s), (int)r.ec);
    auto r2 = std::from_chars(s, s + 4, v);           // leading 'x' -> invalid_argument, ptr == first
    printf("inv ec=%d ptr_first=%d\n", (int)r2.ec, (int)(r2.ptr == s));
    const char* big = "99999999999";
    int i = 0;
    auto r3 = std::from_chars(big, big + 11, i);      // result_out_of_range
    printf("oor ec=%d\n", (int)(r3.ec == std::errc::result_out_of_range));
    unsigned long u = 0;
    const char* hx = "ff";
    auto r4 = std::from_chars(hx, hx + 2, u, 16);
    printf("hex=%lu ec=%d\n", u, (int)r4.ec);
    double d = 0;
    const char* fl = "2.5xyz";
    auto r5 = std::from_chars(fl, fl + 6, d);
    printf("d=%.2f consumed=%ld ec=%d\n", d, (long)(r5.ptr - fl), (int)r5.ec);
    return 0;
}
