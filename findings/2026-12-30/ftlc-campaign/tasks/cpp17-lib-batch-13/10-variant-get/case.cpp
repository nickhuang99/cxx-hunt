// std::get(variant) (C++17): index and type overloads, rvalue, wrong index throws bad_variant_access
#include <variant>
#include <cstdio>
#include <string>
#include <utility>
int main() {
    std::variant<int, std::string> v = 42;
    printf("i=%d s=%d\n", std::get<0>(v), (int)std::holds_alternative<int>(v));
    v = std::string("hello");
    std::get<std::string>(v) += "!";
    printf("now=%zu %s\n", v.index(), std::get<1>(v).c_str());
    std::string moved = std::get<1>(std::move(v));
    printf("moved=%s\n", moved.c_str());
    int caught = 0;
    try { (void)std::get<0>(v); } catch (const std::bad_variant_access&) { caught = 1; }
    printf("caught=%d\n", caught);
    return 0;
}
