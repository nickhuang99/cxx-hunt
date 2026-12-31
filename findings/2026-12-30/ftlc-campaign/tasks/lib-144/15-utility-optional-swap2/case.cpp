#include <optional>
#include <cstdio>
int main() {
    std::optional<int> a(1), b(2), n;
    std::swap(a, b);
    std::swap(a, n);
    std::printf("a=%d b=%d n=%d nval=%d\n", (int)a.has_value(), *b, (int)n.has_value(), *n);
    return 0;
}
