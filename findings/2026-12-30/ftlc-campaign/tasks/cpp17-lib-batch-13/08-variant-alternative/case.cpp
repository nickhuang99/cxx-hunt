// variant_alternative / variant_alternative_t (C++17): index-addressable, cv-propagating
#include <variant>
#include <type_traits>
#include <cstdio>
int main() {
    using V = std::variant<int, double, const char*>;
    static_assert(std::is_same_v<std::variant_alternative_t<0, V>, int>);
    static_assert(std::is_same_v<std::variant_alternative_t<1, V>, double>);
    static_assert(std::is_same_v<std::variant_alternative_t<2, V>, const char*>);
    static_assert(std::is_same_v<std::variant_alternative<1, const V>::type, const double>);
    static_assert(std::is_same_v<std::variant_alternative<0, volatile V>::type, volatile int>);
    static_assert(std::is_same_v<std::variant_alternative<1, const volatile V>::type, const volatile double>);
    printf("ok\n");
    return 0;
}
