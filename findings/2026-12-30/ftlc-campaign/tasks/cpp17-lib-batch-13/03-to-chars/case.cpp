// std::to_chars (C++17, P0067R5): integer bases + floating point shortest / fixed / hex
#include <charconv>
#include <cstdio>
#include <cstring>
int main() {
    char b[64];
    auto r1 = std::to_chars(b, b + 64, 255);                 // base 10 default
    printf("i10=%.*s ec=%d\n", (int)(r1.ptr - b), b, (int)r1.ec);
    auto r2 = std::to_chars(b, b + 64, 255, 16);
    printf("i16=%.*s\n", (int)(r2.ptr - b), b);
    auto r3 = std::to_chars(b, b + 64, -128, 2);
    printf("i2=%.*s\n", (int)(r3.ptr - b), b);
    char small[2];
    auto r4 = std::to_chars(small, small + 2, 12345);         // value_too_large
    printf("small ec=%d ptr_at_end=%d\n", (int)r4.ec, (int)(r4.ptr == small + 2));
    auto r5 = std::to_chars(b, b + 64, 1.5);                  // shortest round-trip
    printf("d=%.*s ec=%d\n", (int)(r5.ptr - b), b, (int)r5.ec);
    auto r6 = std::to_chars(b, b + 64, 1.5, std::chars_format::fixed, 3);
    printf("f=%.*s\n", (int)(r6.ptr - b), b);
    auto r7 = std::to_chars(b, b + 64, 0.1, std::chars_format::scientific, 2);
    printf("s=%.*s\n", (int)(r7.ptr - b), b);
    auto r8 = std::to_chars(b, b + 64, 1.0, std::chars_format::hex);
    printf("h=%.*s\n", (int)(r8.ptr - b), b);
    return 0;
}
