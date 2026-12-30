// P0088R3 — std::variant (C++17)
#include <variant>
#include <string>
#include <cstdio>

int main() {
    std::variant<int, std::string> v = 42;
    std::printf("%zu %d\n", v.index(), std::get<int>(v));
    v = std::string("abc");
    std::printf("%zu %s\n", v.index(), std::get<std::string>(v).c_str());
    // type-based access and wrong-type throws bad_variant_access
    try {
        (void)std::get<int>(v);
        std::printf("no-throw\n");
    } catch (const std::bad_variant_access&) {
        std::printf("bad-variant-access\n");
    }
    // get_if returns nullptr on mismatch
    std::printf("%d %d\n", (int)(std::get_if<int>(&v) == 0),
                (int)(std::get_if<std::string>(&v) != 0));
    // valueless_by_exception / holds_alternative
    std::printf("%d %d\n", (int)std::holds_alternative<std::string>(v),
                (int)v.valueless_by_exception());
    // visitation with overload set (C++17 overloaded-lambda idiom)
    struct Overload {
        int operator()(int x) const { return x * 2; }
        int operator()(const std::string& s) const { return (int)s.size(); }
    };
    std::printf("%d\n", std::visit(Overload{}, v));
    v = 21;
    std::printf("%d\n", std::visit(Overload{}, v));
    // comparison: index first, then value
    std::variant<int, std::string> a = 1, b = std::string("x");
    std::printf("%d %d\n", (int)(a < b), (int)(a == std::variant<int, std::string>(1)));
    // emplace and monostate (first alternative default-constructible)
    std::variant<std::monostate, int> m;
    std::printf("%zu %d\n", m.index(), (int)std::holds_alternative<std::monostate>(m));
    m.emplace<int>(5);
    std::printf("%zu %d\n", m.index(), std::get<int>(m));
    // move semantics of contained object
    std::variant<int, std::string> mv = std::string("moved");
    std::variant<int, std::string> mv2 = std::move(mv);
    std::printf("%s\n", std::get<std::string>(mv2).c_str());
    return 0;
}
