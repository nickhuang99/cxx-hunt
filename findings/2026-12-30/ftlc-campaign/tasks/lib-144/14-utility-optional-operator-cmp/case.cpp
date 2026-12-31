#include <optional>
#include <cstdio>
int main() {
    std::optional<int> a(1), b(2), n;
    std::printf("lt=%d eq=%d n_lt=%d val=%d\n", (int)(a < b), (int)(a == a), (int)(n < a), (int)(a == std::optional<int>(1)));
    return 0;
}
