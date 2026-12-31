#include <utility>
#include <type_traits>
#include <cstdio>
int main() {
    auto p = std::make_pair(1, 2.5);
    std::printf("f=%d s=%.1f is_pair=%d\n", p.first, p.second,
        (int)std::is_same_v<decltype(p), std::pair<int, double>>);
    return 0;
}
