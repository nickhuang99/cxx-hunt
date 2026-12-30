// feature: std::hash<std::basic_stacktrace> (P0881R7, C++23)
// page: utility/basic_stacktrace/hash (local: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/basic_stacktrace/hash.html)
// ISO: [stacktrace.hash] — template<class Allocator> struct hash<basic_stacktrace<Allocator>>;
//      operator() 为 noexcept，且相等对象同哈希。
// why: 让整条堆栈对象可作 unordered 容器的键（按调用栈签名去重/统计）。
// case: 典型用法（默认 stacktrace 的 hash、等值哈希、unordered_set 去重）
//       + 边界（noexcept、可默认构造、默认 stacktrace 亦为空对象）
#include <stacktrace>
#include <unordered_set>
#include <functional>
#include <cstdio>
#include <type_traits>

int main() {
    std::hash<std::stacktrace> h;
    static_assert(noexcept(h(std::stacktrace{})));

    // (1) 典型: 两个空 stacktrace 相等 → 同哈希
    std::stacktrace a, b;
    bool eq_hash = (h(a) == h(b));

    // (2) 典型: unordered_set 去重
    std::unordered_set<std::stacktrace> set;
    set.insert(a);
    set.insert(b);
    bool dedup = (set.size() == 1);

    // (3) 边界: current() 得到的 stacktrace 也能哈希（同一对象两次哈希一致）
    auto cur = std::stacktrace::current();
    bool cur_ok = (h(cur) == h(cur));

    std::printf("default_ctor=%d eq_hash=%d dedup=%d cur_ok=%d\n",
                (int)std::is_default_constructible_v<std::hash<std::stacktrace>>,
                (int)eq_hash, (int)dedup, (int)cur_ok);
    return 0;
}
