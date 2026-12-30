// 05-copyable-box: /*copyable-box*/ (until C++23) / /*movable-box*/ (since C++23) exposition-only helper (P2494R2).
// Observable effect: a range adaptor storing a MOVE-ONLY (move_constructible, not copy_constructible) value
// is allowed since C++23 because its member is specified as movable-box<T> (P2494R2 relaxed copyable-box to
// movable-box). ranges::repeat_view is one such adaptor (views::repeat(value, n)).
#include <ranges>
#include <vector>
#include <cstdio>
#include <type_traits>
struct MoveOnly {
    int v;
    explicit MoveOnly(int x) : v(x) {}
    MoveOnly(const MoveOnly&) = delete;
    MoveOnly& operator=(const MoveOnly&) = delete;
    MoveOnly(MoveOnly&&) = default;
    MoveOnly& operator=(MoveOnly&&) = default;
};
int main() {
    static_assert(std::move_constructible<MoveOnly>);
    static_assert(!std::copy_constructible<MoveOnly>);
    // repeat_view stores its value in a movable-box<W>: a move-only value is accepted (P2494R2)
    auto rep = std::views::repeat(MoveOnly{7}, 3);
    int n = 0, sum = 0;
    for (auto&& x : rep) { sum += x.v; ++n; }
    // the classic copyable-predicate case through views::filter (copyable-box / movable-box holding a lambda)
    auto f = std::views::filter([](int x) { return x > 2; });
    static_assert(std::is_copy_constructible_v<decltype(f)>);
    int m = 0;
    for (int x : std::views::iota(1, 6) | f) { (void)x; ++m; }
    std::printf("n=%d sum=%d m=%d\n", n, sum, m);
    return 0;
}
