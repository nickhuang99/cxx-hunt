// std::chars_format (C++17): enum class BitmaskType; general == fixed | scientific
#include <charconv>
#include <cstdio>
int main() {
    static_assert(std::is_enum_v<std::chars_format>);
    printf("gen_eq=%d sci=%d fix=%d hex=%d\n",
           (int)(std::chars_format::general == (std::chars_format::fixed | std::chars_format::scientific)),
           (int)((int)std::chars_format::scientific != 0), (int)((int)std::chars_format::fixed != 0),
           (int)((int)std::chars_format::hex != 0));
    std::chars_format f = std::chars_format::fixed | std::chars_format::scientific;
    printf("bitand=%d\n", (int)(f & std::chars_format::fixed) != 0);
    char b[64];
    auto r = std::to_chars(b, b + 64, 1234.5, std::chars_format::fixed, 1);
    printf("fixed1=%.*s\n", (int)(r.ptr - b), b);
    auto r2 = std::to_chars(b, b + 64, 1234.5, std::chars_format::general, 4);
    printf("gen4=%.*s\n", (int)(r2.ptr - b), b);
    return 0;
}
