// P0798R8: Monadic operations for std::optional (and_then/transform/or_else)
#include <optional>
#include <cstdio>
#include <string>

std::optional<int> parse(const std::string& s) {
    if (s.empty()) return std::nullopt;
    return (int)s.size();
}

int main() {
    auto r = std::optional<int>(4)
                 .and_then([](int x) { return std::optional<int>(x * 2); })
                 .transform([](int x) { return x + 1; })
                 .or_else([]() -> std::optional<int> { return 0; });
    auto f = std::optional<int>(5).transform([](int) { return 7; }).transform([](int) { return 8; });
    auto g = std::optional<int>(5).and_then([](int x) -> std::optional<int> {
        return x > 3 ? std::optional<int>(x) : std::nullopt;
    });
    auto z = std::optional<int>().or_else([]() -> std::optional<int> { return 99; });
    auto n = std::optional<int>().and_then([](int x) { return std::optional<int>(x); });
    auto lv = parse("hello").transform([](int n) { return n * 10; }).value_or(-1);
    auto lv0 = parse("").transform([](int n) { return n * 10; }).value_or(-1);
    std::printf("r=%d f=%d g=%d z=%d n_has=%d lv=%d lv0=%d\n",
                *r, *f, *g, *z, (int)n.has_value(), lv, lv0);
    return 0;
}
