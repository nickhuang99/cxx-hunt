// 08-vi-cbegin: view_interface<D>::cbegin() (C++23) — default implementation, const range
#include <ranges>
#include <vector>
#include <iterator>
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
    static_assert(std::ranges::range<const MyView>);
    static_assert(std::same_as<decltype(mv.cbegin()), std::vector<int>::const_iterator>);
    auto ci = mv.cbegin();
    std::printf("cbegin=%d", *ci);
    std::printf(" type_ok=%d", (int)std::is_const_v<std::remove_reference_t<std::iter_reference_t<decltype(ci)>>>);
    MyView const cm;
    auto ci2 = cm.cbegin();
    std::printf(" const_cbegin=%d", *ci2);
    std::vector<int> w{5, 6};
    std::ranges::subrange sr(w.begin(), w.end());
    std::printf(" subrange=%d", *sr.cbegin());
    std::printf(" n=%td\n", cm.cend() - cm.cbegin());
    return 0;
}
