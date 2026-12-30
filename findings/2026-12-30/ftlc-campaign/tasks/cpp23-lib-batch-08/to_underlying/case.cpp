#include <utility>
#include <type_traits>
#include <cstdio>
enum class E : signed char { a = 1, neg = -3 };
enum class Wide : unsigned long long { big = 1ULL<<40 };
enum Plain { p = 7 };
int main(){
    static_assert(std::is_same_v<decltype(std::to_underlying(E::a)), signed char>);
    static_assert(std::is_same_v<decltype(std::to_underlying(Wide::big)), unsigned long long>);
    static_assert(std::is_same_v<decltype(std::to_underlying(p)), unsigned int>);
    std::to_underlying(E::a); // constexpr-usable
    constexpr auto v = std::to_underlying(E::neg);
    static_assert(v == -3);
    auto b = std::to_underlying(Wide::big);
    int n = std::to_underlying(E::neg);
    std::printf("%d %u %llu %d\n", (int)v, (unsigned)std::to_underlying(p), b, n);
}
