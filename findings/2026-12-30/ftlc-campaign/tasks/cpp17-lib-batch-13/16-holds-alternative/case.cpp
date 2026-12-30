// std::holds_alternative (C++17): true iff variant currently holds T
#include <variant>
#include <cstdio>
#include <string>
struct Throwy { Throwy() = default; Throwy(int) { throw 1; } };
int main() {
    std::variant<int, std::string> v = 1;
    printf("int=%d str=%d\n", (int)std::holds_alternative<int>(v), (int)std::holds_alternative<std::string>(v));
    v = std::string("x");
    printf("int=%d str=%d\n", (int)std::holds_alternative<int>(v), (int)std::holds_alternative<std::string>(v));
    std::variant<int, Throwy> t;
    try { t.emplace<1>(1); } catch (int) {}
    printf("valueless_holds=%d\n", (int)std::holds_alternative<int>(t));
    return 0;
}
