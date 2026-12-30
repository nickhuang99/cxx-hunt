// 02-nothrow_concepts — std::ranges no-throw-* concepts  (P0896R4 / [specialized.algorithms])
// -std=c++20 -O0 three-way: ftlc 0.5.5 / gcc 16.2.0 / clang 23.1.7
#include <memory>
#include <ranges>
#include <concepts>
#include <cstdio>
#include <cstddef>
#include <new>
struct LvIt { int* p; using value_type=int; using difference_type=std::ptrdiff_t;
    int& operator*() const { return *p; } LvIt& operator++() { ++p; return *this; }
    LvIt operator++(int) { LvIt t=*this; ++p; return t; }
    bool operator==(const LvIt& o) const { return p==o.p; } };
struct PrIt { int* p; using value_type=int; using difference_type=std::ptrdiff_t;
    int operator*() const { return *p; } PrIt& operator++() { ++p; return *this; }
    PrIt operator++(int) { PrIt t=*this; ++p; return t; }
    bool operator==(const PrIt& o) const { return p==o.p; } };
static_assert(std::input_iterator<LvIt>, "LvIt must be an input_iterator");
static_assert(std::sentinel_for<LvIt, LvIt>, "sentinel_for");
static_assert(!std::is_lvalue_reference_v<decltype(*PrIt{nullptr})>, "PrIt deref is prvalue");
struct LvRange { int* b; int* e; LvIt begin() const { return {b}; } LvIt end() const { return {e}; } };
static_assert(std::ranges::input_range<LvRange>);
template<class R> constexpr bool lv_ref_range = std::is_lvalue_reference_v<decltype(*std::ranges::begin(std::declval<R&>()))>;
int main() {
    alignas(int) unsigned char src[sizeof(int)*3];
    int s[3] = {4,5,6};
    for (int i = 0; i < 3; ++i) ::new (src + i*sizeof(int)) int(s[i]);
    int d[3] = {0,0,0};
    LvRange r{reinterpret_cast<int*>(src), reinterpret_cast<int*>(src) + 3};
    auto res = std::ranges::uninitialized_copy(r, d);
    std::ranges::destroy(d, res.out);
    std::printf("copy=%d,%d,%d in_ok=%d lv=%d\n", d[0], d[1], d[2], (int)(res.in.p != reinterpret_cast<int*>(src)+3), (int)lv_ref_range<LvRange>);
    int one = 0;
    LvRange rv{&one, &one + 1};
    auto r2 = std::ranges::uninitialized_fill(std::ranges::begin(rv), std::ranges::end(rv), 9);
    std::printf("fill_boundary=%d,%d\n", one, (int)(r2.p == &one + 1));
}
