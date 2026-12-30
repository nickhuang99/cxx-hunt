// cppreference example for elements_of: generator co_yield elements_of(range)
#include <generator>
#include <ranges>
#include <string_view>
#include <cstdio>
template <bool Elementwise>
std::generator<int> gen(std::ranges::input_range auto&& r) {
    if constexpr (Elementwise) co_yield std::ranges::elements_of(r);
    else co_yield (int)r.size();
}
int main() {
    auto test = std::string_view{"test"};
    for (int x : gen<true>(test)) std::printf("[%d] ", x);
    std::printf("\n");
    for (int x : gen<false>(test)) std::printf("[%d] ", x);
    std::printf("\n");
}
