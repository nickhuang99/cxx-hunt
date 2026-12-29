// P0849R8: auto(x) and auto{x} — the decay-copy (C++23)
// Why: there was no way to get a decayed, prvalue copy of an expression
// (e.g. an lvalue array or a const value) in the language; you had to write
// std::decay_t<decltype(x)>(x) or a wrapper template. auto(x) makes a
// decay-copy in idiomatic syntax.
#include <cstdio>
#include <type_traits>

int main() {
    int arr[3] = {1, 2, 3};
    const int ci = 7;
    int x = 41;
    int& rx = x;

    auto a = auto(arr);       // int[3] -> int* prvalue (array decays)
    auto b = auto(ci);        // const int -> int prvalue
    auto c = auto{x};         // brace form (single element)
    auto d = auto(rx);        // int prvalue copy
    d += 1;

    static_assert(std::is_same_v<decltype(a), int*>, "array decays");
    static_assert(std::is_same_v<decltype(b), int>, "const stripped");
    static_assert(std::is_same_v<decltype(auto(ci)), int>, "prvalue copy");
    static_assert(std::is_same_v<decltype(c), int>, "brace form is int");

    auto e = auto("hello");   // const char[6] -> const char*
    static_assert(std::is_same_v<decltype(e), const char*>, "string literal decays");

    std::printf("a=%d,%d,%d b=%d c=%d d=%d x=%d e=%s\n",
                a[0], a[1], a[2], b, c, d, x, e);
    return 0;
}
