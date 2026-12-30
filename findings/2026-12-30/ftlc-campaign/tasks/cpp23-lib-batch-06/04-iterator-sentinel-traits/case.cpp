// ranges::iterator_t / const_iterator_t / sentinel_t / const_sentinel_t (P2278R4 for the const_ ones)
#include <ranges>
#include <vector>
#include <iterator>
#include <type_traits>
#include <cstddef>
#include <cstdio>

// non-common range: distinct iterator / sentinel types
struct SplitRange {
    struct It {
        using value_type = int; using difference_type = std::ptrdiff_t;
        using iterator_concept = std::forward_iterator_tag;
        int* p = nullptr;
        int operator*() const { return *p; }
        It& operator++() { ++p; return *this; }
        It operator++(int) { It t = *this; ++p; return t; }
        bool operator==(const It& o) const { return p == o.p; }
    };
    struct Sent { int* p = nullptr; bool operator==(const It& it) const { return it.p == p; } };
    int* b; int* e;
    It begin() const { return It{b}; }
    Sent end() const { return Sent{e}; }
};
static_assert(std::ranges::forward_range<SplitRange>);
static_assert(!std::ranges::common_range<SplitRange>);

int main() {
    using V = std::vector<int>&;
    static_assert(std::is_same_v<std::ranges::iterator_t<V>, std::vector<int>::iterator>);
    static_assert(std::is_same_v<std::ranges::sentinel_t<V>, std::vector<int>::iterator>);
    static_assert(std::is_same_v<std::ranges::const_iterator_t<V>, std::vector<int>::const_iterator>);
    static_assert(std::is_same_v<std::ranges::const_sentinel_t<V>, std::vector<int>::const_iterator>);
    int a[3]{1, 2, 3};
    static_assert(std::is_same_v<std::ranges::iterator_t<int(&)[3]>, int*>);
    static_assert(std::is_same_v<std::ranges::const_iterator_t<int(&)[3]>, const int*>);
    static_assert(std::is_same_v<std::ranges::sentinel_t<SplitRange>, SplitRange::Sent>);
    static_assert(!std::is_same_v<std::ranges::iterator_t<SplitRange>, std::ranges::sentinel_t<SplitRange>>);
    static_assert(std::is_same_v<std::ranges::iterator_t<SplitRange>, SplitRange::It>);
    static_assert(std::is_same_v<std::ranges::const_iterator_t<const SplitRange>, SplitRange::It>);

    std::vector<int> v{1, 2, 3, 4};
    int arr[3]{7, 8, 9};
    SplitRange sr{arr, arr + 3};
    int n = 0;
    std::ranges::iterator_t<SplitRange> it = std::ranges::begin(sr); auto en = std::ranges::end(sr);
    for (; !(it == en); ++it) ++n;
    std::printf("n=%d span=%td cit=%d\n", n, std::ranges::cend(v) - std::ranges::cbegin(v),
                (int)std::is_same_v<std::ranges::const_sentinel_t<V>, std::vector<int>::const_iterator>);
    return 0;
}
