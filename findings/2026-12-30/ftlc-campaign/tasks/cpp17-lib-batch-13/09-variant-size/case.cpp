// variant_size / variant_size_v (C++17), cv-qualified specialisations
#include <variant>
#include <type_traits>
#include <cstdio>
int main() {
    using V = std::variant<int, double, char>;
    static_assert(std::variant_size_v<V> == 3);
    static_assert(std::variant_size_v<const V> == 3);
    static_assert(std::variant_size_v<volatile V> == 3);
    static_assert(std::variant_size_v<const volatile V> == 3);
    static_assert(std::variant_size<V>::value == 3);
    printf("size=%zu\n", (size_t)std::variant_size_v<V>);
    return 0;
}
