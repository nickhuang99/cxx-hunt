// 03-range-adaptor-closure: std::ranges::range_adaptor_closure (P2387R3) — cppreference example + composition/piping
#include <ranges>
#include <string_view>
#include <cstdio>
// cppreference example (verbatim shape): Slice derives from range_adaptor_closure<Slice>
struct Slice : std::ranges::range_adaptor_closure<Slice> {
    std::size_t start = 0;
    std::size_t end = std::string_view::npos;
    constexpr std::string_view operator()(std::string_view sv) const { return sv.substr(start, end - start); }
};
int main() {
    constexpr std::string_view str = "01234567";
    constexpr Slice slicer{ .start = 1, .end = 6 };
    // use slicer as a normal function object
    constexpr auto sv1 = slicer(str);
    static_assert(sv1 == "12345");
    // use slicer as a range adaptor closure object
    constexpr auto sv2 = str | slicer;
    static_assert(sv2 == "12345");
    // range adaptor closures can be composed
    constexpr auto slice_and_drop = slicer | std::views::drop(2);
    static_assert(std::string_view(str | slice_and_drop) == "345");
    // runtime use of the composed closure on a string_view
    std::string out;
    for (char c : std::string_view("abcdefgh") | (Slice{} | std::views::take(2))) out.push_back(c);
    // a closure composed from a built-in adaptor object
    auto dt = std::views::drop(2) | std::views::take(3);
    std::string out2;
    for (char c : std::string_view("abcdefg") | dt) out2.push_back(c);
    std::printf("sv1=%d sv2=%d sd=%d out=%s out2=%s\n", (int)sv1.size(), (int)sv2.size(), (int)std::string_view(str | slice_and_drop).size(), out.c_str(), out2.c_str());
    return 0;
}
