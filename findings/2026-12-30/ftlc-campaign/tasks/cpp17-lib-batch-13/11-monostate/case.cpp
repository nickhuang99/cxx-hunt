// std::monostate (C++17): placeholder alternative, makes variant default-constructible
#include <variant>
#include <cstdio>
#include <type_traits>
int main() {
    static_assert(std::is_default_constructible_v<std::monostate>);
    static_assert(std::is_trivially_copyable_v<std::monostate>);
    std::variant<std::monostate, int> v;          // default constructs monostate
    printf("idx=%zu mono=%d\n", v.index(), (int)std::holds_alternative<std::monostate>(v));
    std::monostate a, b;
    printf("eq=%d lt=%d\n", (int)(a == b), (int)(a < b));
    v = 7;
    std::variant<std::monostate, int> w;
    printf("order=%d\n", (int)(v > w));
    return 0;
}
