// P2278R4: std::ranges::constant_range concept
#include <ranges>
#include <vector>
#include <span>
#include <iterator>
#include <type_traits>
#include <cstddef>
#include <cstdio>

template <class R>
concept Const = std::ranges::constant_range<R>;

// custom range whose iterator yields prvalue int (a "constant iterator")
struct PrRange {
    struct It {
        using value_type = int; using difference_type = std::ptrdiff_t;
        using iterator_concept = std::input_iterator_tag;
        int operator*() const { return 1; }
        It& operator++() { return *this; }
        It operator++(int) { return *this; }
        bool operator==(const It&) const { return true; }
    };
    It begin() const { return It{}; }
    It end() const { return It{}; }
};
static_assert(std::ranges::input_range<PrRange>);
static_assert(Const<PrRange>);

int main() {
    std::vector<int> v{1, 2, 3};
    static_assert(!Const<std::vector<int>&>);
    static_assert(Const<const std::vector<int>&>);
    static_assert(!Const<std::span<int>>);
    static_assert(Const<std::span<const int>>);
    static_assert(!Const<decltype(std::views::all(v))>);
    auto ac = v | std::views::as_const;
    static_assert(Const<decltype(ac)>);
    auto f = v | std::views::filter([](int x) { return x > 1; }) | std::views::as_const;
    static_assert(Const<decltype(f)>);
    int s = 0;
    for (int x : f) s += x;
    std::printf("const=%d,%d,%d,%d,%d,%d s=%d\n", (int)Const<PrRange>, (int)Const<decltype(ac)>, (int)Const<decltype(f)>,
                (int)Const<const std::vector<int>&>, (int)Const<std::span<int>>, (int)Const<decltype(std::views::all(v))>, s);
    return 0;
}
