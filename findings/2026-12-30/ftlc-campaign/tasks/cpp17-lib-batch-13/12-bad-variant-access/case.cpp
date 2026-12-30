// std::bad_variant_access (C++17): thrown by std::get / std::get_if(index) on mismatch and by visit on valueless
#include <variant>
#include <cstdio>
#include <string>
struct Throwy { Throwy() = default; Throwy(int) { throw 1; } };
int main() {
    std::variant<int, std::string> v = 1;
    int n = 0;
    try { (void)std::get<std::string>(v); } catch (const std::bad_variant_access& e) { n++; printf("what=%s\n", e.what()); }
    try { (void)std::get<1>(v); } catch (const std::exception&) { n++; }
    std::variant<int, Throwy> t;
    try { t.emplace<1>(5); } catch (int) {}
    printf("valueless=%d caught=%d\n", (int)t.valueless_by_exception(), n);
    int n2 = 0;
    try { std::visit([](auto&&) { return 0; }, t); } catch (const std::bad_variant_access&) { n2 = 1; }
    printf("visit_threw=%d\n", n2);
    return 0;
}
