#include <optional>
#include <functional>
#include <cstdio>
int main() {
    std::hash<std::optional<int>> h;
    std::hash<int> hi;
    std::optional<int> a(5), b(5), n;
    std::printf("eq=%d val=%d ne=%d\n", (int)(h(a) == h(b)), (int)(h(a) == hi(5)), (int)(h(n) != h(a)));
    return 0;
}
