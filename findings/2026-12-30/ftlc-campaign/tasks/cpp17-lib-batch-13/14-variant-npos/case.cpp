// std::variant_npos (C++17): index() of a valueless_by_exception variant == variant_npos
#include <variant>
#include <cstdio>
#include <cstddef>
struct Throwy { Throwy() = default; Throwy(int) { throw 1; } };
int main() {
    printf("npos=%d is_max=%d\n", (int)(std::variant_npos == std::variant_npos), (int)(std::variant_npos == (std::size_t)-1));
    std::variant<int, Throwy> t;
    try { t.emplace<1>(3); } catch (int) {}
    printf("valueless=%d idx_is_npos=%d\n", (int)t.valueless_by_exception(), (int)(t.index() == std::variant_npos));
    return 0;
}
