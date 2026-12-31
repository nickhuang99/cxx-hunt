#include <optional>
#include <cstdio>
int main() {
    std::optional<int> a = std::nullopt;
    std::optional<int> b{std::nullopt};
    std::optional<int> c(5);
    c = std::nullopt;
    std::printf("a=%d b=%d c=%d eq=%d\n", (int)a.has_value(), (int)b.has_value(), (int)c.has_value(), (int)(a == std::nullopt));
    return 0;
}
