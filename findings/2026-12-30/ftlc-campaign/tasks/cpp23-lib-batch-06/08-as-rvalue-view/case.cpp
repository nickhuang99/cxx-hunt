// P2446R2: views::as_rvalue / as_rvalue_view — iterate an lvalue range as rvalues (move)
#include <ranges>
#include <vector>
#include <memory>
#include <string>
#include <type_traits>
#include <cstdio>

int main() {
    std::vector<std::string> v{"alpha", "beta"};
    auto rv = std::make_unique<int[]>(0); (void)rv;
    auto r = v | std::views::as_rvalue;
    static_assert(std::is_same_v<std::ranges::range_reference_t<decltype(r)>, std::string&&>);
    static_assert(std::ranges::input_range<decltype(r)>);
    std::string out;
    for (auto&& s : r) out += s + ";";
    std::printf("%s moved=%zu\n", out.c_str(), v.size());
    // rvalue vector directly is already rvalue range; as_rvalue over a prvalue range
    std::vector<int> w{1, 2, 3};
    auto ir = std::views::as_rvalue(w);
    static_assert(std::is_same_v<std::ranges::range_reference_t<decltype(ir)>, int&&>);
    int s = 0;
    for (auto&& x : w | std::views::as_rvalue) s += x;
    std::printf("s=%d\n", s);
    return 0;
}
