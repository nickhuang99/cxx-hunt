// P1085R2 — Remove comparison operators of std::span (they were removed in C++20 by this DR)
// cppreference: container/span — note "operator== was removed / span has no comparison operators"
#include <span>
#include <cstdio>
#include <type_traits>
#include <vector>

template <class T, class = void>
struct has_eq : std::false_type {};
template <class T>
struct has_eq<T, std::void_t<decltype(std::declval<const T&>() == std::declval<const T&>())>>
    : std::true_type {};

template <class T, class = void>
struct has_lt : std::false_type {};
template <class T>
struct has_lt<T, std::void_t<decltype(std::declval<const T&>() < std::declval<const T&>())>>
    : std::true_type {};

int main() {
    static_assert(!has_eq<std::span<int>>::value, "span must not have operator==");
    static_assert(!has_lt<std::span<int>>::value, "span must not have operator<");
    // comparison of the *elements* still works via ranges or manual checks
    std::vector<int> v{1, 2, 3};
    std::span<int> s(v);
    bool same = s.size() == 3 && s[0] == 1 && s[1] == 2 && s[2] == 3;
    std::printf("size=%zu same=%d\n", s.size(), (int)same);
    return 0;
}
