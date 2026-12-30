#include <type_traits>

struct S {
    constexpr S(const auto... c)
        requires (std::is_same_v<decltype(c), const char> && ...)
    {}
};

constexpr auto f() { return S('a', 'b'); }

int main() {}
