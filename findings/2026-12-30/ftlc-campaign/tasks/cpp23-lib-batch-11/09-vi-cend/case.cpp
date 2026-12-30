// 09-vi-cend: view_interface<D>::cend() (C++23)
#include <ranges>
#include <vector>
#include <string>
#include <cstdio>
struct MyView : std::ranges::view_interface<MyView> {
    std::vector<int> v{1, 2, 3};
    auto begin() { return v.begin(); }
    auto end() { return v.end(); }
    auto begin() const { return v.cbegin(); }
    auto end() const { return v.cend(); }
};
int main() {
    MyView mv;
    static_assert(std::same_as<decltype(mv.cend()), std::vector<int>::const_iterator>);
    auto ce = mv.cend();
    std::printf("cend=%d", ce - mv.cbegin() == 3);
    MyView const cm;
    std::printf(" cend_const=%d", cm.cend() - cm.cbegin() == 3);
    std::printf(" val=%d", *(cm.cend() - 1));
    std::string s = "ab";
    auto r = std::ranges::subrange(s.begin(), s.end());
    std::printf(" sub=%td", r.cend() - r.cbegin());
    std::printf(" n=%zu\n", (size_t)std::ranges::distance(mv.cbegin(), mv.cend()));
    return 0;
}
