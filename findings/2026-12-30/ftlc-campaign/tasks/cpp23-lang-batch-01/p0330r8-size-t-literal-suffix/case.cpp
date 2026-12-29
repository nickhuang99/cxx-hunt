// P0330R8: Literal suffix for (signed) size_t — uz / zu (C++23)
// Why: before C++23 there was no way to write a literal of type std::size_t;
// you had to static_cast or use a size_t constant. 'uz'/'zu' give a size_t
// literal directly (avoids narrowing / sign-compare / ODR issues with varargs).
#include <cstdio>
#include <cstddef>
#include <type_traits>

int main() {
    // Signed-ness and type: uz/zu -> size_t, no suffix -> int
    auto a = 42uz;
    auto b = 42zu;
    auto c = 42;
    static_assert(std::is_same_v<decltype(a), std::size_t>, "42uz is size_t");
    static_assert(std::is_same_v<decltype(b), std::size_t>, "42zu is size_t");
    static_assert(!std::is_same_v<decltype(c), std::size_t>, "42 is int");

    // Hex / octal / binary / digit separators
    auto h = 0xFFuz;
    auto o = 077zu;
    auto bn = 0b1010uz;
    auto sep = 1'000'000zu;

    // A literal too large for unsigned long long would have been a problem:
    // uz makes it size_t directly.
    auto big = 0xFFFFFFFFFFFFFFFFuz;   // 64-bit size_t max as size_t literal

    // Type of combining with other integral types: usual arithmetic conversions
    static_assert(std::is_same_v<decltype(1uz + 1), std::size_t>, "size_t + int -> size_t");
    static_assert(std::is_same_v<decltype(sizeof(int)), std::size_t>, "");

    std::printf("a=%zu b=%zu c=%d h=%zu o=%zu bn=%zu sep=%zu big=%zu\n",
                a, b, c, h, o, bn, sep, big);
    std::printf("sz=%zu\n", sizeof(a));
    return 0;
}
