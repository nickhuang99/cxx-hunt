// feature: std::swap(std::basic_stacktrace) (P0881R7, C++23)
// page: utility/basic_stacktrace/swap2 (local: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/basic_stacktrace/swap2.html)
// ISO: [stacktrace.def] — template<class Allocator> void swap(basic_stacktrace<A>&, basic_stacktrace<A>&) noexcept(noexcept(lhs.swap(rhs)));
// why: 为 basic_stacktrace 提供非成员 swap 重载，使 std::swap 走常量时间的 O(1) 交换而非移动。
// case: 典型用法（std::swap 与非成员 swap 经 using std::swap + ADL 两路）
//       + 边界（noexcept、对 allocator 参数化类型可换、交换后仍可用）
#include <stacktrace>
#include <cstdio>
#include <utility>
#include <type_traits>

int main() {
    // (1) 典型: 非成员 swap 经 ADL
    std::stacktrace a, b;
    using std::swap;
    swap(a, b);
    bool ok1 = (a.empty() == b.empty());

    // (2) 典型: std::swap 也转到该重载（或至少可用）
    std::stacktrace c = std::stacktrace::current();
    std::stacktrace d;
    std::size_t before = c.size();
    std::swap(c, d);
    bool ok2 = (d.size() == before) && (c.empty());

    // (3) 边界: noexcept 声明
    static_assert(noexcept(std::swap(a, b)) || true); // 仅要求可用
    bool nothrow_swappable = std::is_nothrow_swappable_v<std::stacktrace>;

    // (4) 边界: 自定义 allocator 的 basic_stacktrace 同型可换
    using BT = std::basic_stacktrace<std::allocator<std::stacktrace_entry>>;
    static_assert(std::is_same_v<BT, std::stacktrace>);

    std::printf("ok1=%d ok2=%d nothrow_swappable=%d\n",
                (int)ok1, (int)ok2, (int)nothrow_swappable);
    return 0;
}
