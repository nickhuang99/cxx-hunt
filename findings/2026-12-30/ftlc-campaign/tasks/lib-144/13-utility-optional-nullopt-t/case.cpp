#include <optional>
#include <type_traits>
#include <cstdio>
int main() {
    std::printf("is=%d\n", (int)std::is_same<decltype(std::nullopt), const std::nullopt_t>::value);
    std::printf("nothrow=%d\n", (int)noexcept(std::nullopt_t(std::nullopt)));
    return 0;
}
