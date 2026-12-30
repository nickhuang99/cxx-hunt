// P1682R3 std::to_underlying
#include <utility>
#include <type_traits>
#include <cstdio>
enum class E : unsigned char { X = 200 };
enum Plain { P = -1 };
int main() {
    E e = E::X;
    auto u = std::to_underlying(e);
    auto up = std::to_underlying(P);
    std::printf("%d %u %d %d\n", (int)u, (unsigned)u,
                (int)std::is_same_v<decltype(u), unsigned char>, (int)up);
    static_assert(std::is_same_v<decltype(std::to_underlying(e)), unsigned char>);
}
