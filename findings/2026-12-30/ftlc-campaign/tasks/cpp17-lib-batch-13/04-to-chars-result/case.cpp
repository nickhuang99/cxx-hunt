// std::to_chars_result (C++17): ptr points past last written, ec == errc{}; on failure ptr == last, value_too_large
#include <charconv>
#include <cstdio>
#include <system_error>
#include <cstddef>
int main() {
    char b[32];
    std::to_chars_result r = std::to_chars(b, b + 32, 98765);
    static_assert(std::is_same_v<decltype(r.ptr), char*>);
    static_assert(std::is_same_v<decltype(r.ec), std::errc>);
    printf("len=%ld ec_ok=%d\n", (long)(r.ptr - b), (int)(r.ec == std::errc{}));
    char tiny[1];
    auto f = std::to_chars(tiny, tiny + 1, 100);
    printf("fail ec=%d at_end=%d\n", (int)(f.ec == std::errc::value_too_large), (int)(f.ptr == tiny + 1));
    return 0;
}
