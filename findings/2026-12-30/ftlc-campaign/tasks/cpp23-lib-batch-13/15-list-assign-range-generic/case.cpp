// feature: assign_range 泛型约束（container-compatible-range<T>：input_range，元素可转换）
// page: container/list/assign_range (local: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/list/assign_range.html)
// why: 约束是 input_range（不必是 forward range），单遍 range 必须可用。
// case: ① 单遍 input range ② transform_view 元素类型转换（int ← long）③ 返回值 void
#include <list>
#include <ranges>
#include <vector>
#include <cstdio>
#include <type_traits>

struct OneShot {
    struct It {
        using value_type = int; using difference_type = std::ptrdiff_t;
        using iterator_concept = std::input_iterator_tag;
        int n;
        int operator*() const { return n; }
        It& operator++() { ++n; return *this; }
        void operator++(int) { ++n; }
        bool operator==(const It& o) const { return n == o.n; }
    };
    It b_, e_;
    It begin() const { return b_; }
    It end() const { return e_; }
};

int main() {
    std::list<int> l{1, 2, 3};
    static_assert(std::is_void_v<decltype(l.assign_range(std::vector<int>{}))>);
    l.assign_range(OneShot{{5}, {8}});
    std::printf("n=%zu:", l.size());
    for (int x : l) std::printf(" %d", x);
    std::vector<long> ls{9L, 10L};
    l.assign_range(std::views::transform(ls, [](long x){ return int(x + 1); }));
    std::printf(" -> n=%zu:", l.size());
    for (int x : l) std::printf(" %d", x);
    std::printf("\n");
    return 0;
}
