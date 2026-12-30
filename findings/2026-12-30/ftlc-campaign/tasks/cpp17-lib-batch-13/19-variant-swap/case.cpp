// std::swap(std::variant) and variant::swap (C++17): same index, cross index, noexcept condition
#include <variant>
#include <cstdio>
#include <string>
#include <utility>
int main() {
    std::variant<int, std::string> a = 1, b = 2;
    std::swap(a, b);
    printf("same=%d %d\n", std::get<0>(a), std::get<0>(b));
    std::variant<int, std::string> c = 5, d = std::string("hi");
    std::swap(c, d);
    printf("cross=%zu %s %zu %d\n", c.index(), std::get<1>(c).c_str(), d.index(), std::get<0>(d));
    c.swap(d);
    printf("back=%zu %d %zu %s\n", c.index(), std::get<0>(c), d.index(), std::get<1>(d).c_str());
    static_assert(std::is_swappable_v<std::variant<int, std::string>>);
    printf("noexcept=%d\n", (int)noexcept(std::swap(c, d)));
    return 0;
}
