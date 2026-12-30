// std::from_chars_result (C++17): ptr == first on invalid_argument, ptr == last on out-of-range, ec == errc{} on success
#include <charconv>
#include <cstdio>
#include <system_error>
int main() {
    const char* s = "42z";
    int v = 0;
    std::from_chars_result r = std::from_chars(s, s + 3, v);
    static_assert(std::is_same_v<decltype(r.ptr), const char*>);
    static_assert(std::is_same_v<decltype(r.ec), std::errc>);
    printf("v=%d off=%ld ec=%d\n", v, (long)(r.ptr - s), (int)r.ec);
    const char* bad = "nope";
    auto r2 = std::from_chars(bad, bad + 4, v);
    printf("inv at_first=%d ec=%d\n", (int)(r2.ptr == bad), (int)r2.ec);
    return 0;
}
