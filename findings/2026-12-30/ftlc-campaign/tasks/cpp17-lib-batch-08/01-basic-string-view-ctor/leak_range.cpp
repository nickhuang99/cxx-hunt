// neg.cpp — constructs that are NOT part of C++17 (cppreference (5): It/End ctor is since C++20,
// (6) range ctor is since C++23). Under -std=c++17 gcc 16.2.0 / clang 23.1.7 reject both.
#include <string_view>
struct R { const char* p = "hello"; const char* begin() const { return p; } const char* end() const { return p + 5; } };
int main() {
    const char a[] = "abcdef";
    std::string_view v1(a, a + 4);   // (5) template<class It, class End> — since C++20
    R r;
    std::string_view v2(r);          // (6) template<class R> explicit — since C++23
    return int(v1.size() + v2.size());
}
