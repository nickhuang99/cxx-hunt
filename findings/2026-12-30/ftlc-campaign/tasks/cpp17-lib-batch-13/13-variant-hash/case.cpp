// std::hash<std::variant> (C++17): enabled iff all alternatives hashable; equal variants hash equal
#include <variant>
#include <functional>
#include <string>
#include <cstdio>
int main() {
    using V = std::variant<int, std::string>;
    V a = 42, b = 42, c = std::string("abc"), d = std::string("abc"), e = 7;
    std::hash<V> h;
    printf("eq=%d %d neq=%d\n", (int)(h(a) == h(b)), (int)(h(c) == h(d)), (int)(h(a) != h(e)));
    return 0;
}
