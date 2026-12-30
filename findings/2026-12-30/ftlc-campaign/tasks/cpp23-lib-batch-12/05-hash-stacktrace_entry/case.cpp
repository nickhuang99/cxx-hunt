// feature: std::hash<std::stacktrace_entry> (P0881R7, C++23)
// page: utility/stacktrace_entry/hash (local: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/stacktrace_entry/hash.html)
// ISO: [stacktrace.hash]  — template<> struct hash<std::stacktrace_entry>; noexcept operator()
// why: 让 stacktrace_entry 可作 unordered_map/set 的键（去重帧、按帧统计）。
// case: 典型用法（hash 默认/当前 entry，等值同哈希、放进 unordered_set 去重）
//       + 边界（noexcept、hash 可默认构造、与 std::hash 的 enable rule）
#include <stacktrace>
#include <unordered_set>
#include <functional>
#include <cstdio>
#include <type_traits>

int main() {
    std::hash<std::stacktrace_entry> h;

    // (1) 边界: 默认构造的 stacktrace_entry 是「空帧」，哈希可用
    std::stacktrace_entry e0{};
    std::size_t hv0 = h(e0);

    // (2) 典型: 两个相等条目哈希相等（默认帧 self-equal）
    std::stacktrace_entry e0b{};
    bool eq_hash = (hv0 == h(e0b));

    // (3) noexcept 要求
    static_assert(noexcept(h(e0)));
    static_assert(std::is_default_constructible_v<std::hash<std::stacktrace_entry>>);

    // (4) 典型: 放进 unordered_set（去重）
    std::unordered_set<std::stacktrace_entry> set;
    set.insert(e0);
    set.insert(e0b);
    bool set_dedup = (set.size() == 1);

    // (5) 边界: 用 current() 的帧哈希也会被调用（stub 下 size()==0，不取 []）
    auto st = std::stacktrace::current();
    bool cur_block_ok = true;
    if (!st.empty()) {
        std::size_t hv1 = h(st[0]);
        cur_block_ok = (hv1 == h(st[0]));
    }

    std::printf("has_default=%d eq_hash=%d set_dedup=%d cur_ok=%d\n",
                (int)std::is_default_constructible_v<std::hash<std::stacktrace_entry>>,
                (int)eq_hash, (int)set_dedup, (int)cur_block_ok);
    return 0;
}
