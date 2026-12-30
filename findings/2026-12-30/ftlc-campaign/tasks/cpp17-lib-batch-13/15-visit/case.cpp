// std::visit (C++17): single/multi variant visitation, generic lambda, overload set, return value
#include <variant>
#include <cstdio>
#include <string>
struct Over {
    int operator()(int x) const { return x; }
    int operator()(double x) const { return (int)x * 10; }
    int operator()(const std::string& x) const { return (int)x.size() * 100; }
};
int main() {
    std::variant<int, double, std::string> v = 5;
    auto show = [](const auto& x) -> int {
        if constexpr (std::is_same_v<std::decay_t<decltype(x)>, std::string>) return (int)x.size();
        else return (int)x;
    };
    printf("v1=%d\n", std::visit(show, v));
    v = 2.9;
    printf("v2=%d\n", std::visit(Over{}, v));
    v = std::string("hello");
    printf("v3=%d\n", std::visit(show, v));
    std::variant<int, long> a = 2, b = 3L;
    auto add = [](int x, long y) { return x + (int)y; };
    printf("sum=%d\n", std::visit(add, a, b));
    std::visit([](auto&& x) { (void)x; }, v);   // void return
    return 0;
}
